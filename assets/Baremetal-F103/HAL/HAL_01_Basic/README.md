# HAL_01_Basic

## 打开与接线

在 µVision 5 中打开同目录的 `HAL_01_Basic.uvprojx`，选择 Rebuild。工程自带启动文件和所用的驱动源码，依赖路径均为相对路径。构建环境为 Arm Compiler 5.06 update 5 和 Keil.STM32F1xx_DFP 2.2.0。源文件按 UTF-8 打开，Tab 宽 4。

**目标假设**　STM32F103C8T6，外部高速晶振 8 MHz，PLL ×9，内核 72 MHz，APB1 为 36 MHz，APB2 为 72 MHz。无引导区偏移。芯片型号相同也需核对板上晶振和接线。时钟异常时检查 `System/Clock.c` 和晶振。

- PC13 低电平点亮板载 LED。PB1 内部上拉，按键另一端接地。上电已按住时先松开。未用串口的基础组可只接按键。
- SysTick 为 1 ms，分组 4，抢占优先级 8，子优先级 0。优先级定义见 `User/InterruptConfig.h`。HAL_Init 设置分组，HAL_IncTick 维护时基。

## 01　一次按下只切换一次 LED

先读 `User/main.c`，再看 `Hardware/Key.c` 的 `Sample`、`Stable`、`ChangeMs`。候选电平持续稳定 20 ms 才提交一次变化。松手只更新状态，主循环不等待松手。

| 操作 | 预期 |
|---|---|
| 上电或按住 PB1 复位 | 灯灭。保持按住不会触发 |
| 松开稳定后按一下 | 灯亮 |
| 一直按住 | 灯保持亮 |
| 松开后再次按下 | 灯灭 |

观察 `LightOn` 和 PC13 输出。若行为反向，先确认板载 LED 是否低有效。对比两个库时查看 `Hardware/Board.c` 和 `System/Clock.c`，消抖代码完全相同。

## 代码来源与验证边界

STM32F1 HAL 1.1.1 与配套 CMSIS。按 HAL 接口手写 Keil 工程，未生成 CubeMX 配置。 厂商文件保留原始声明。示例应用、驱动适配和验证流程单独编写。引脚与定时器查阅 [STM32F103x8 数据手册](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf) 和 [RM0008](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)。

本次完整重建为 0 错误、0 警告。Flash 镜像占用 3064 字节，静态 RAM 1040 字节。串口、ADC、GPIO、PWM 与晶振未在实物上测试。
