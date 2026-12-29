# HAL_02_Monitor

## 打开与接线

在 µVision 5 中打开同目录的 `HAL_02_Monitor.uvprojx`，选择 Rebuild。工程自带启动文件和所用的驱动源码，依赖路径均为相对路径。构建环境为 Arm Compiler 5.06 update 5 和 Keil.STM32F1xx_DFP 2.2.0。源文件按 UTF-8 打开，Tab 宽 4。

**目标假设**　STM32F103C8T6，外部高速晶振 8 MHz，PLL ×9，内核 72 MHz，APB1 为 36 MHz，APB2 为 72 MHz。无引导区偏移。芯片型号相同也需核对板上晶振和接线。时钟异常时检查 `System/Clock.c` 和晶振。

- PC13 低电平点亮板载 LED。PB1 内部上拉，按键另一端接地。上电已按住时先松开。未用串口的基础组可只接按键。
- SysTick 为 1 ms，分组 4，抢占优先级 8，子优先级 0。优先级定义见 `User/InterruptConfig.h`。HAL_Init 设置分组，HAL_IncTick 维护时基。
- USART1 的 PA9 接 USB 转 TTL 接收端，PA10 接发送端，共地，使用 3.3 V 逻辑。115200、8N1，无流控。发送大写 ASCII 单字节，回车和换行被忽略。USART1 抢占优先级 4，子优先级 0。
- 中断读取状态和数据后入队。前台每轮最多消费一个字符、发送一个字节。接收可存 63 字节，满时舍弃新字节。发送可存 255 字节，空间不足时舍弃整行。Watch 可查看 `SerialStats` 的 RxErrors、RxDropped、TxDropped。超量输入可能丢命令，不将串口当作独立停机保护。

## 02　显式周期调度、ADC 和串口

PA1 是 ADC1 通道 1。将电位器两端跨接到 3.3 V 与 GND，滑动端接 PA1。没有电位器时可用板上 GND 或 3.3 V 做端点验证，悬空值无意义。ADC 时钟 12 MHz，连续转换。示例按 3300 mV 换算，实际参考电压不同会产生偏差。

| 任务 | 目标间隔 | 观察位置 |
|---|---:|---|
| 接收命令、尝试发一个字节 | 每轮 | System/Serial.c |
| 按键采样 | 5 ms | Hardware/Key.c |
| 读取最近 ADC 样本 | 20 ms | App/Monitor.c |
| 周期上报 | 200 ms | Monitor_Report |
| PC13 反相 | 500 ms | User/main.c |

上电默认自动上报。示例行 `ADC=2048 MV=1650 STREAM=1`。目标间隔从本次执行重新计时，不积压补发。ADC 没有新结果时报告 `ADC NOT READY`。

| 输入 | 预期 |
|---|---|
| `0` | 返回 `STREAM OFF`，停止周期上报，采样与心跳继续 |
| `?` | 返回最近样本，不改变上报开关 |
| `1` | 返回 `STREAM ON`，恢复上报；重复发送仍逐次应答 |
| PB1 | 切换上报开关 |
| 其他非换行字符 | 返回 `ERR CMD` |

验收时先关上报，再改变电位器位置，等至少一个采样周期后查询。确认数值仍更新，心跳正常。重点对照 `Hardware/Sensor.c` 的 ADC 校准、启动与非阻塞读值。

## 代码来源与验证边界

STM32F1 HAL 1.1.1 与配套 CMSIS。按 HAL 接口手写 Keil 工程，未生成 CubeMX 配置。 USART1 由 HAL 初始化，收发使用 F1 的 RXNE 中断和 TXE 标志，直接访问 SR/DR，不与 HAL_UART_Receive_IT 并用。 厂商文件保留原始声明。示例应用、驱动适配和验证流程单独编写。引脚与定时器查阅 [STM32F103x8 数据手册](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf) 和 [RM0008](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)。

本次完整重建为 0 错误、0 警告。Flash 镜像占用 6964 字节，静态 RAM 1504 字节。串口、ADC、GPIO、PWM 与晶振未在实物上测试。
