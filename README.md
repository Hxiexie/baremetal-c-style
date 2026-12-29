# baremetal-c-style · 代码风格-裸机

给需要亲自审核 AI 代码的单片机开发者。一套中文 Codex Skill，配有六份可以独立编译的 STM32F103C8T6 裸机工程。风格约束覆盖 Keil C51、STM32 标准库和 HAL，示例工程均为 STM32。

[阅读核心规则](SKILL.md) · [查看六份工程](assets/Baremetal-F103/README.md) · [审核清单](references/review.md) · [第三方说明](THIRD_PARTY_NOTICES.md)

## 安装到 Codex

复制下面这一行，直接发给 Codex。

```text
帮我安装 https://github.com/Hxiexie/baremetal-c-style
```

安装后，在固件工程中输入 `$baremetal-c-style`，从列表中选择这个 Skill，再写下你的需求。如果列表里没有显示，重启 Codex 后再试。

<details>
<summary>手动安装（ZIP）</summary>

下载 ZIP 并解压。如果从 GitHub 下载，目录名可能带有 `-main` 后缀。找到直接包含 `SKILL.md` 的目录，把它作为一个整体复制到以下**一个**位置，最终目录名用 `baremetal-c-style`。有旧版时先备份，避免重复安装。

| 范围 | 安装完成后应存在的文件 |
|---|---|
| 当前项目 | `<项目根目录>/.agents/skills/baremetal-c-style/SKILL.md` |
| 个人全局 | `~/.agents/skills/baremetal-c-style/SKILL.md` |

Windows 的 `~` 对应用户主目录。详见 [Codex Skills 使用说明](https://developers.openai.com/codex/skills/)。

</details>

只想阅读或编译示例？直接打开 [六份工程](assets/Baremetal-F103/README.md)，无须安装 Skill。

> **使用与授权**　原创内容允许非商业学习、研究、修改和免费分享。分享时请保留作者 Hxiexie、项目地址和[许可协议](LICENSE)。商业使用须事先取得书面授权。[第三方组件](THIRD_PARTY_NOTICES.md)遵循各自的许可条款。

## 它会怎样改变一次修改

> 把夹爪打开角度从 75° 改成 80°，其他行为不变。

先找当前工程实际使用的角度参数，核对单位、范围和调用位置。只改目标参数，保留关闭角度、PWM 周期和动作顺序。若驱动已有硬件保护，继续沿用。没有依据就不新增使能开关、忙碌拒绝、去重或延时。

审查时，先给出能从源码复现的问题。例如发现两个驱动选择了不同的 NVIC 分组，应追踪初始化顺序和最终生效的优先级，指出受影响的向量，避免直接重排所有中断。

## 使用示例

在目标固件工程中发送下面任意一条请求。

```text
$baremetal-c-style 审查当前工程的中断分组与抢占关系，给出源码位置，先不要修改。
```

```text
$baremetal-c-style 给原来的串口增加查询命令。沿用现有接收队列和协议，保留原有发送周期。
```

```text
$baremetal-c-style 参考 HAL 的多周期示例，把显示刷新改成非阻塞。说明哪些调用时机发生了变化。
```

## 对照工程

每组使用相同的主循环和业务逻辑，先看流程，再比较不同库的时基、GPIO、串口与定时器。点击表中链接查看接线、命令和验收步骤。

| 练习 | SPL 标准库 | HAL 库 | 重点 |
|---|---|---|---|
| 01　按键与 LED | [SPL Basic](assets/Baremetal-F103/SPL/SPL_01_Basic/README.md) | [HAL Basic](assets/Baremetal-F103/HAL/HAL_01_Basic/README.md) | 消抖、长按、上电状态 |
| 02　ADC 采样与串口 | [SPL Monitor](assets/Baremetal-F103/SPL/SPL_02_Monitor/README.md) | [HAL Monitor](assets/Baremetal-F103/HAL/HAL_02_Monitor/README.md) | 时间片、环形队列、非阻塞收发 |
| 03　两段调速 | [SPL Control](assets/Baremetal-F103/SPL/SPL_03_Control/README.md) | [HAL Control](assets/Baremetal-F103/HAL/HAL_03_Control/README.md) | PID、动作状态机、PWM、故障恢复 |

**编译**　将单个工程目录复制到工作区，使用 Keil µVision 5 打开其中的 `.uvprojx`，执行 Rebuild。验证环境为 Arm Compiler 5.06 update 5 和 Keil.STM32F1xx_DFP 2.2.0。源包不含 HEX，编译后在 `Objects` 目录生成。

**上板前**　示例假定外部 8 MHz 晶振、72 MHz 系统时钟。控制组默认使用软件模型模拟转速，但 PA0 可输出真实 PWM。首次验证保持执行机构断开。已完成编译与主机逻辑测试，尚未进行实物验证。

## 在电脑上运行测试

从本仓库根目录执行。需要 Python 3.9+ 和 GCC、Clang 或 Zig，任选一个命令。测试程序在临时目录内构建，模拟外设并执行示例主循环，不依赖 Keil 或开发板。

```sh
python assets/Baremetal-F103/Tests/run.py gcc
python assets/Baremetal-F103/Tests/run.py clang
python assets/Baremetal-F103/Tests/run.py zig cc
```

## 规范索引

[书写与接口](references/writing.md) · [架构与时间](references/architecture.md) · [资源与中断](references/interrupts.md) · [指令与数据](references/commands.md) · [平台差异](references/platforms.md) · [审核与验证](references/review.md)

## 授权

[Hxiexie / baremetal-c-style](https://github.com/Hxiexie/baremetal-c-style) 的原创文档和自写代码采用[非商业使用与分享许可协议](LICENSE)。未经书面授权，不得销售原版或修改版、打包进付费资源，或作为付费课程、会员服务和商业软件的赠品。改名、翻译或重新包装后仍适用这些限制。

独立编写或由 AI 生成、未包含本项目受版权保护内容的代码，不因使用本 Skill 而受本协议约束。

第三方组件保留各自声明和适用条款，见[第三方说明](THIRD_PARTY_NOTICES.md)。本项目与芯片、工具及平台厂商无隶属关系。
