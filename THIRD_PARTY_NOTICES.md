# 第三方组件与来源

本目录的说明只针对 `assets/Baremetal-F103/` 内的依赖。根目录的[非商业使用与分享许可协议](LICENSE)仅适用于项目原创内容。厂商许可文件只对应各自组件，不适用于本项目的原创内容。

| 组件 | 所在位置 | 随附材料 |
|---|---|---|
| STMicroelectronics STM32F10x Standard Peripheral Library V3.5.0 | `SPL/*/Library` 和 `SPL/*/Start` 中的 ST 文件 | 保留原文件声明。文件内容已与 V3.5.0 原包核对，忽略换行差异 |
| Arm CMSIS Cortex-M3 V1.30 | `SPL/*/Start/core_cm3.c` 与 `core_cm3.h` | [原包中的 Arm 许可正文](third-party-notices/ARM-CMSIS-V1.30.txt)，由 `Libraries/CMSIS/License.doc` 提取，保留原文 |
| STM32F1xx HAL Driver V1.1.1 | `HAL/*/Library` 及 `HAL/*/User/stm32f1xx_hal_conf.h` | 原文件内含版权、再分发条件与免责声明。配置头按示例启用模块并设置时基优先级 |
| ST 设备支持文件与 Arm CMSIS 内核头 | `HAL/*/Start` | 保留各自文件中的版权、再分发条件与免责声明 |

ST 标准库的产品编号是 [STSW-STM32054](https://www.st.com/en/embedded-software/stsw-stm32054.html)。另附 ST 提供的 [SLA0048 文档副本](third-party-notices/STSW-STM32054-SLA0048.pdf) 和 [官方文件地址](https://www.st.com/resource/en/license/sla0048_stsw-stm32054.pdf)。产品页可能已更新。本项目采用历史版 V3.5.0，随附的当前文档供核对来源，不声称它替代了取得旧版本时的条款。

请在复制工程时保留对应的源文件声明和许可材料。Keil µVision、编译器、Device Family Pack 和主机 C 编译器未随包分发。
