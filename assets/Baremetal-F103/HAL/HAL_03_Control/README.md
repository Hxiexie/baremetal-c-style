# HAL_03_Control

## 打开与接线

在 µVision 5 中打开同目录的 `HAL_03_Control.uvprojx`，选择 Rebuild。工程自带启动文件和所用的驱动源码，依赖路径均为相对路径。构建环境为 Arm Compiler 5.06 update 5 和 Keil.STM32F1xx_DFP 2.2.0。源文件按 UTF-8 打开，Tab 宽 4。

**目标假设**　STM32F103C8T6，外部高速晶振 8 MHz，PLL ×9，内核 72 MHz，APB1 为 36 MHz，APB2 为 72 MHz。无引导区偏移。芯片型号相同也需核对板上晶振和接线。时钟异常时检查 `System/Clock.c` 和晶振。

- PC13 低电平点亮板载 LED。PB1 内部上拉，按键另一端接地。上电已按住时先松开。未用串口的基础组可只接按键。
- SysTick 为 1 ms，分组 4，抢占优先级 8，子优先级 0。优先级定义见 `User/InterruptConfig.h`。HAL_Init 设置分组，HAL_IncTick 维护时基。
- USART1 的 PA9 接 USB 转 TTL 接收端，PA10 接发送端，共地，使用 3.3 V 逻辑。115200、8N1，无流控。发送大写 ASCII 单字节，回车和换行被忽略。USART1 抢占优先级 4，子优先级 0。
- 中断读取状态和数据后入队。前台每轮最多消费一个字符、发送一个字节。接收可存 63 字节，满时舍弃新字节。发送可存 255 字节，空间不足时舍弃整行。Watch 可查看 `SerialStats` 的 RxErrors、RxDropped、TxDropped。超量输入可能丢命令，不将串口当作独立停机保护。

## 03　两段速度闭环

**默认是软件电机模型反馈，PA0 同时输出真实 PWM。** 首次验证只接串口和示波器，保持执行机构断开。PWM 仅为逻辑信号。软件的 X 命令、超时检测与 0 占空比不能替代硬件保护，也不等同于机械制动。

### 跑一轮

1. 默认 `USE_ENCODER=0`。上电应见 `SIM IDLE REF=0 RPM=0 PWM=0`。约每 100 ms 一行。PB1 和 G 均可启动。
2. 发 `G` 收到 `START`。PC13 亮，先以 300 RPM 为目标，约 2 s 后切到 600 RPM，约 4 s 时回到 IDLE 并上报 `DONE`。模型转速有惯性，停机后逐渐下降。PWM 字段单位为千分比。
3. 运行中再发 `G` 返回 `BUSY`，当前流程继续。发 `?` 查询。发 `X` 或运行中按 PB1 结束流程，写入零占空比，返回 `STOP`。输出更新受 PWM 预装载影响。
4. 两次控制处理间隔超过 30 ms 且仍在运行时，下一次处理会写零并报告 `FAULT TIMING`。只在软件恢复执行且时基正常时有效。故障时 G 返回 `FAULT SEND X`，发送 X 或按 PB1 清除故障，清除不会启动。随后需再次启动。

### 跟踪一条控制路径

| 位置 | 作用 |
|---|---|
| User/main.c | 主循环，按键 5 ms，控制目标 10 ms，状态上报 100 ms |
| App/Control.c | 统一接收按键和串口请求，维护 STOPPED、LOW_SPEED、HIGH_SPEED、TIMING_FAULT，决定唯一目标和输出 |
| App/ControlConfig.h | 目标、阶段长度、最大间隔、反馈选择、PID 参数 |
| App/SpeedPID.c | 使用实测间隔，测量值微分，饱和时限制积分，0～1000 输出 |
| Hardware/Feedback.c | 上一周期输出驱动一阶模型，或从 TIM3 计数差换算速度 |
| Hardware/Drive.c | TIM2_CH1，PA0，定时器 72 MHz，PSC=0，ARR=3599，20 kHz |

Watch 建议看 `State`、`TargetRPM`、`MeasuredRPM`、`Duty`、`Integral`。上位机监视时应先看行首 SIM 或 ENC。启动与轮询的 BUSY 语义只适用于本例的单条定长动作。

### 可选编码器实验

保持驱动器断开，将 `App/ControlConfig.h` 中的 `USE_ENCODER` 从 0 改为 1 并全量重编译。启动行首改为 ENC。此时 PA6、PA7 为 TIM3_CH1/CH2，接 3.3 V 正交信号 A/B， TIM3 以 16 位计数。默认 1200 是示例每圈**解码后总计数**，按实物和减速比重新设置。相邻采样绝对计数差须小于 32768。

先在 IDLE 手转检查读数方向和大小，无需发送 G。该例为单方向速度实验，不含功率驱动器配置、反接判断、堵转保护或独立停机回路。无反馈时控制器仍可能增大输出。PID 参数适用于模型，不能直接作为真实电机整定值。默认编译生成 SIM 版本。ENC 分支也已在副本中编译验证。

## 代码来源与验证边界

STM32F1 HAL 1.1.1 与配套 CMSIS。按 HAL 接口手写 Keil 工程，未生成 CubeMX 配置。 USART1 由 HAL 初始化，收发使用 F1 的 RXNE 中断和 TXE 标志，直接访问 SR/DR，不与 HAL_UART_Receive_IT 并用。 厂商文件保留原始声明。示例应用、驱动适配和验证流程单独编写。引脚与定时器查阅 [STM32F103x8 数据手册](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf) 和 [RM0008](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)。

本次完整重建为 0 错误、0 警告。Flash 镜像占用 7492 字节，静态 RAM 1536 字节。串口、ADC、GPIO、PWM 与晶振未在实物上测试。
