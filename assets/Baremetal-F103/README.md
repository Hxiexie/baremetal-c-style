# 六份 STM32F103C8T6 裸机对照工程

先选功能，再选库。每份工程都有独立的 Keil 5 工程文件、启动文件、所需库、源码和接线说明。可以单独复制整个工程子目录。构建后在 `Objects` 下生成 HEX。用 µVision 打开同名 `.uvprojx` 后按 Rebuild，无需在两个工程之间配置共享路径。

| 功能与入口 | 标准库 SPL | HAL |
|---|---|---|
| 01　按键切换 LED | [说明](SPL/SPL_01_Basic/README.md) · [主循环](SPL/SPL_01_Basic/User/main.c) | [说明](HAL/HAL_01_Basic/README.md) · [主循环](HAL/HAL_01_Basic/User/main.c) |
| 02　周期采样与串口交互 | [说明](SPL/SPL_02_Monitor/README.md) · [主循环](SPL/SPL_02_Monitor/User/main.c) | [说明](HAL/HAL_02_Monitor/README.md) · [主循环](HAL/HAL_02_Monitor/User/main.c) |
| 03　PWM 与速度 PID | [说明](SPL/SPL_03_Control/README.md) · [主循环](SPL/SPL_03_Control/User/main.c) | [说明](HAL/HAL_03_Control/README.md) · [主循环](HAL/HAL_03_Control/User/main.c) |

## 第一次使用

- 目标为 STM32F103C8T6，外部 8 MHz 高速晶振，内核 72 MHz，Flash 64 KiB，SRAM 20 KiB。镜像从 0x08000000 起始。假定无引导程序偏移。烧录前核对接线和板上资源。
- 通用为 PC13 低有效 LED、PB1 按键接地。02、03 接 USART1 的 PA9/PA10，3.3 V TTL，115200 8N1。02 的 PA1 用于模拟输入。
- **03 上电零输出。默认 SIM 模式有真实 PA0 PWM 波形，速度来自软件模型。先只接串口和示波器。** 发送 G 启动两段调速，X 停止，? 查询。可选编码器模式与限制详见 03 的说明。
- 工程源文件按 UTF-8 打开。若 Keil 缺少匹配环境，核对 Arm Compiler 5.06 和 Keil.STM32F1xx_DFP 2.2.0。本包为手写裸机工程，不需要 RTOS 或 CubeMX 生成步骤。

## 如何用作代码风格参照

同一组的 `User/main.c`、`Hardware/Key.c`、`App` 和串口队列保持相同。先读主循环，再按需要对照 System 中的时基与串口、Hardware 中的板级适配。01 不增加调度框架，02 展示显式时间片，03 把动作状态与 PID 留在应用层。所有数值、引脚和忙碌处理只属于这些示例，移植时以真实设备为准。

## 构建与测试

| 工程 | Flash / B | 静态 RAM / B | 错误 / 警告 |
|---|---:|---:|---:|
| HAL_01_Basic | 3064 | 1040 | 0 / 0 |
| HAL_02_Monitor | 6964 | 1504 | 0 / 0 |
| HAL_03_Control | 7492 | 1536 | 0 / 0 |
| SPL_01_Basic | 1440 | 1056 | 0 / 0 |
| SPL_02_Monitor | 4260 | 1424 | 0 / 0 |
| SPL_03_Control | 5396 | 1448 | 0 / 0 |

资源来自 Keil 全量重建的链接结果。另在临时副本编译了两份 `USE_ENCODER=1` 分支，SPL 为 5560 B Flash，HAL 为 7872 B Flash，均 0 错误、0 警告。已验证 HEX 记录校验和、向量入口、Flash/RAM 边界和配对应用源码一致性。

主机回归测试直接编译原主循环和应用模块，替换时钟、GPIO、串口、ADC 和 PWM，默认控制组运行真实的 C 语言反馈模型。六份均通过。复测需 Python 3.9+ 与 C 编译器，在本目录执行 `python Tests/run.py gcc` 或 `python Tests/run.py zig cc`。仅在电脑上构建运行测试程序，不下载到设备。

| 组 | 主机测试覆盖 |
|---|---|
| 01 | 复位时按住、抖动、长按、二次触发、毫秒计数回绕 |
| 02 | 队列满、未就绪、采样换算、串口开关、按键切换、心跳和回绕 |
| 03 | 队列满、上电、重复启动、低高速收敛、到时结束、停止、超期与恢复、回绕 |

**尚未上板。** 主机测试不验证晶振、接线、真实中断时延、ADC 精度、PWM 波形、功率级或编码器反馈。分发包只带源码。重新构建即可生成相应的固件。
