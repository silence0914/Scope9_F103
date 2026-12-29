# 项目 9 · Scope9_F103 工作计划（阶段划分）

> 依据：`D:\APP\Ai\workspace\stm32\PROJECT_09_KICKOFF.md`（F1–F7 / V1–V7 / 引脚 / 复用 / 任务划分以它为准）
> 目的：把 M0–M5 拆成 13 个可独立推进、可独立验证的阶段；每次只做一段，做完汇报并等确认。
> 创建时间：2026-12-27
> 当前状态：P01–P04 已完成（P04 的 CMake 分层构建已接入 Bsp/Drv/Task 并编译下载通过）；P05 进行中：OLED(I2C DMA) 与 USART1 DMA 最小自检已通过，待补 PC13 1 Hz 心跳、TaskUi 100 ms 轮询、OLED `Scope9` 与串口启动行

---

## 0. 当前快照（只读核对）

- 工程目录：`D:\APP\Ai\workspace\stm32\Scope9_F103`（已由用户创建）
- 芯片/封装：STM32F103C8T6 / LQFP48；CubeMX 6.15.0；固件包 STM32Cube FW_F1 V1.8.7；CMake + GCC 目标
- 现有内容：CubeMX 基线工程（`Core/`、`Drivers/`、`Middlewares/`、`cmake/`、`build/`、`.ioc`、启动文件、链接脚本、`CMakeLists.txt`、`CMakePresets.json`、`.gitignore`、`docs/`）；`Src/` 已创建：5 组原样复制的 BSP/DRV 文件、改造后的 `bsp_board`、用户新建的 `bsp_usart_dma.h/.c` 与 `bsp_i2c_dma.h/.c`（均在 `Src/Bsp`），以及 `Src/Task` 的 `app_task.c`、`task_usart_test.c` 和 CMake 目标；`Src/App` 尚未创建
- 当前 `.ioc` 事实：HSE 8 MHz→PLL 72 MHz；SWD 已开；HAL 时基 TIM4（1 ms）；FreeRTOS CMSIS v2 + `USE_TIMERS=1`（defaultTask + Timer 任务）；ADC1_IN1(PA1)+TIM3_TRGO（1 kHz）+DMA1_Channel1 循环（半字）；ADC2 单 Rank IN2(PA2)，PA3 模拟预留运行时切换；USART1(PA9/PA10) 115200 8N1 TX/RX DMA（Ch4/Ch5）；I2C1(PB6/PB7) 400 kHz TX/RX DMA（Ch6/Ch7）；PC13 推挽输出；PB0/PB1 上拉+EXTI0/EXTI1 下降沿（NVIC 优先级 5）；TIM1_CH1(PA8) PWM PSC=71，初始 ARR=999/Pulse=499（1000 Hz）
- Git/目录：已有 `.git`（master），最新提交 `2484194`（功能_封装usart i2c DMA发送接收;）；当前 `git status --short` 仅有未跟踪的 `Middlewares/`；`Src/` 与文档已纳入 Git，`docs/` 已存在
- 复用源工程 `Logger8_F103`：已有 `Src/{App,Bsp,Drv,Task,Tool}` 分层、`Middlewares/Third_Party/FreeRTOS`、独立 `.git`
- STM32 技能目录：`D:\APP\Ai\workspace\stm32\.agents\skills`（7 个）

## 1. 必须遵守的开工规则（复述）

1. **非用户主动要求不做代码修改**：要动文件前先说明「改哪个文件哪一行 / 为什么 / 不改会怎样」，用户明确同意后再做。
2. **一次一步**：调用工具前先用一句中文说明要做什么；每完成一步先汇报现象/结果，等下一步。
3. **原样复用**：KICKOFF 5.1 的 BSP/DRV 文件复制必须零改动；每对文件复制后跑
   `git diff --no-index --quiet <源> <目标>` 必须返回 0（same）。参数可疑、注释与实现不符先问，不静默修。
4. **5.2 文件（如 `bsp_board`）**：先原样复制，再单独列出与 Logger8 的差异和修改理由，经同意后在 Scope9 内修改。
5. **不越界**：只改 `Scope9_F103` 内文件；不改 Logger8 或其他工程；需要改 KICKOFF 规划先确认。
6. **编译/烧录分工**：默认不运行 cmake/ninja/编译/烧录；编译、下载、上板验收由用户在 CLion 完成，需要命令行验证时先问。
7. **文档收尾**：代码完成后补 README 与 `docs/VALIDATION.md`；阶段完成后可在本计划末尾追加进度记录。

> 技能已加载参考：`stm32f1-project`、`stm32f1-firmware`；其余技能在对应阶段动手前再加载。

## 2. 技能使用计划

| 技能 | 在哪些阶段用 | 用途 |
|---|---|---|
| `stm32f1-project` | P01、P02、P03、P04 | 识别现有 CMake/CubeMX 工程、重新生成与用户代码保留、目录与生成边界 |
| `stm32f1-configure` | P02、P07、P08、P10 | CubeMX 引脚、时钟、外设、DMA、NVIC、FreeRTOS 配置 |
| `stm32f1-env` | 工具/CubeMX 环境异常时 | 定位 CubeMX、Java、GCC、CMake、Ninja 等 |
| `stm32f1-build` | P04 及构建问题时 | 检查/解释 CMake 目标、链接脚本、编译产物 |
| `stm32f1-firmware` | P05–P12 | HAL/LL、原生 FreeRTOS、任务/队列/互斥、异步通信与回调 |
| `stm32f1-debug` | 运行异常时（HardFault/中断/DMA） | GDB/ST-Link 取证与定位 |
| `stm32f1-flash` | 仅用户明确要求烧录时 | ST-Link/串口下载与校验 |

## 3. 阶段总览

| 阶段 | 名称 | 里程碑 | 目的（一句话） | 核心验证 |
|---|---|---|---|---|
| P01 | 基线冻结与护栏 | M0 | 锁定当前空工程，便于回退和 diff | Git 基线可追溯；无业务代码改动 |
| P02 | CubeMX 基础配置 | M0 | 72 MHz、SWD、FreeRTOS、基础外设就位 | `.ioc` 重载/重新生成正确；CLion 编译下载通过 |
| P03 | 复用文件迁移与校验 | M0 | 5 组原样迁入 + `bsp_board` 改造；`bsp_usart_dma`/`bsp_i2c_dma` 由用户新建 DMA 版本（不复制） | 5.1 每对 `git diff --no-index --quiet` 返回 0；`bsp_board` 差异逐项记录 |
| P04 | CMake 分层构建接入 | M0 | 按 Bsp/Drv/App/Task 接入构建 | CLion 配置/编译通过，不修改 Logger8 |
| P05 | M0 启动自检 | M0 | 心跳 + OLED + 串口启动行跑通 | PC13 1 Hz；OLED `Scope9`；串口启动行 |
| P06 | 状态/参数/UI 任务框架 | M0 支撑 | 互斥快照、TaskUi、按键去抖基础 | 按键单次切换，OLED 刷新正常 |
| P07 | POT1/POT2 采样 | M2 支撑 | ADC2 读两路电位器并映射参数 | THR 0–3300 mV、GEN 100–1000 Hz 连续变化 |
| P08 | M1 连续采样链路 | M1 | ADC1+TIM3+DMA 1 kHz + FireWater 发送 | VOFA+ 波形；串口约 1000 行/秒 |
| P09 | M2 单次/触发/模式/阈值 | M2 | 10 kHz 单次采集、上升沿触发、PB0/POT1 | V3、V4 前半；OLED `TRIG` 递增 |
| P10 | M3 信号发生器 | M3 | PA8 输出 100–1000 Hz 50% 方波 | V2/V4/V5；回接 PA1 验证 |
| P11 | 运行诊断与完整界面 | M4 | TRIG/DROP/UERR、完整状态页、消抖复核 | V1/V6 全项、V7 前半 |
| P12 | 资源水位与 5 min 稳定性 | M5 | 栈/堆水位、连续运行稳定性 | V7 全项；5 min 无复位、DROP=0、UERR=0 |
| P13 | 文档与验收签收 | M5 | README/VALIDATION/提交/tag | V1–V7 记录齐全，可进入项目 10 |

## 4. 阶段详情

### P01 基线冻结与护栏（M0）

**目的**：在改动任何文件前锁定当前 CubeMX 空工程状态，后续每个阶段可回退、可对比。

**功能/交付**
- 记录当前工程与工具链版本（本文件第 0 节已记录）。
- 经用户同意后：初始化 Git 仓库、增加 `.gitignore`（排除 `build/`、`cmake-build-*/`、`.idea/`、`EWARM/` 等）、创建基线提交。
- 本计划文件纳入基线管理；建立 `docs/` 目录留给后续验收记录。

**验证**
- `git status` 干净；存在基线 commit（可另打基线 tag）。
- `.ioc` 仍为 STM32F103C8T6/LQFP48/CMake/FW F1 1.8.7，未被业务改动。
- 与源工程 `Logger8_F103` 仍完全分离，没有修改其他工程。

**依赖/注意**
- 当前 `.git` 已存在（master，已有提交 `8ef503c`）；当前 `.ioc` 已由 P02 更新，具体事实见第 0 节；Git 中仍有未跟踪的 CubeMX 生成文件。

---

### P02 CubeMX 基础配置（M0）

**目的**：搭好 FreeRTOS + 72 MHz + M0 所需外设的硬件配置基线，满足后续任务与外设初始化要求。

**功能/交付**
- 时钟：外部 8 MHz 晶振 → PLL 72 MHz；APB1 = 36 MHz、APB2 = 72 MHz；ADC 时钟 = PCLK2/6 = 12 MHz（动手前确认用户板载晶振频率确为 8 MHz）。
- SYS：Debug 改为 **Serial Wire（SWD）**，释放 PA13/PA14；HAL Timebase Source 改为 **TIM4（1 ms）**；FreeRTOS 使用 SysTick。
- FreeRTOS：按 KICKOFF 配置关键数字——`TOTAL_HEAP_SIZE=10240`、heap 4、tick 1000 Hz、`USE_TIMERS=1`（保留 CMSIS v2 生成的 Timer 任务，优先级 2/栈 256 word）、mutex=1、stack overflow=2、trace=1；保留 CubeMX 生成的 `defaultTask`。
- 基础外设/引脚（以 KICKOFF 引脚表为准）：
  - I2C1：PB6/PB7（OLED 独占）
  - USART1：PA9/PA10，115200 8N1（与新建的 `bsp_usart_dma` DMA 版本配置匹配）
  - GPIO：PC13 推挽输出（LED）；PB0/PB1 输入上拉 + EXTI0/EXTI1 下降沿（按键，NVIC 优先级 5）；PA2/PA3 模拟输入；PA1 模拟输入。
  - 当前 CubeMX 已配置：I2C1 400 kHz + TX/RX DMA（Ch6/Ch7）、USART1 115200 + TX/RX DMA（Ch4/Ch5）、TIM1_CH1 PWM（PA8，PSC=71，初始 ARR=999/Pulse=499）、TIM3 TRGO 1 kHz、ADC1_IN1 + DMA1_Channel1 循环、ADC2 单 Rank IN2（PA3 预留运行时切换）；后续阶段只补应用层与运行时切换/调频逻辑，且不得与 SWD/串口/I2C 冲突。
- 生成后核对生成代码：`MX_*_Init()` 调用顺序、USER CODE 区、FreeRTOS 时钟/堆/中断优先级设置。

**验证**
- `.ioc` 保存后重新打开/重新生成无报错；`PA13/PA14` 保持 SWD；引脚无冲突。
- CubeMX 重新生成后 USER CODE 内容完整保留。
- 用户在 CLion 配置并编译下载通过；调试器可连接；FreeRTOS 调度器正常运行（`defaultTask` 存在）。
- 72 MHz、TIM4 tick、USART1/I2C1 配置值可在生成代码或调试器中核对。
- 对应：F1 的基础；M0 前半。

**依赖/注意**
- `.ioc` 已完成 HSE 8 MHz→72 MHz、SWD、TIM4 时基等配置；若实际晶振或板级时钟与规划不符，先停下来问用户，不自行改 KICKOFF。

---

### P03 复用文件迁移与校验（M0）

**目的**：把可复用驱动原样带入新工程，避免重复造轮子，也避免跨工程改动引发回归。

**功能/交付**
- 原样复制（KICKOFF 5.1）：`bsp_gpio.h/.c`、`bsp_time.h/.c`、`drv_oled.h/.c`、`drv_button.h/.c`、`drv_led.h/.c` 从 `Logger8_F103/Src/` 复制到 `Scope9_F103/Src/`（保持 `Bsp/Inc|Src`、`Drv/Inc|Src` 相对结构）。
- 改造（KICKOFF 5.2）：`bsp_board.h/.c` 先复制后按 Scope9 引脚表和常量改造，差异已经用户确认（不改 Logger8）。
- 新建（KICKOFF 5.3）：`bsp_usart_dma.h/.c`、`bsp_i2c_dma.h/.c` 不复制，由用户新建 DMA 版本；接入与校验随对应用户交付进行。
- **不复制** `bsp_adc`、MPU6050/W25Q64/CRC/计算器工具。

**验证**
- 5.1 每个文件对源/目标跑一次：
  `git diff --no-index --quiet "<源文件>" "<目标文件>"`，返回 0（same）。
- `bsp_board` 的差异逐项记录并经用户确认；`bsp_usart_dma`/`bsp_i2c_dma` 不参与原样复制校验（由用户新建）。
- 复制后先在 Scope9 内提交/记录，保证后续修改可回溯。
- 未触碰 Logger8 或其他工程文件。
- 原样文件不得顺手修改；改造文件的旧工程名/宏/可疑参数逐项报告，经同意后修改。

---

### P04 CMake 分层构建接入（M0）

**目的**：按 Logger8 的 OBJECT 库分层方式接入 Bsp/Drv/App/Task，使后续阶段能增量加入源文件。

**功能/交付**
- 参照 `Logger8_F103/CMakeLists.txt` 与 `Src/*/CMakeLists.txt`，在 Scope9 中建立 `Src/CMakeLists.txt` 及 `Bsp`、`Drv`、`App`、`Task`（必要时 `Tool` 仅当本项目实际需要）子目标；顶层 `CMakeLists.txt` 追加 `add_subdirectory(Src)` 并链接。
- include 路径保持原相对结构，使 P03 的驱动无需改动即可编译。
- 本阶段只接入 P03 已有源文件与空的应用层骨架，不引入无关工具模块。

**验证**
- 用户在 CLion 重新加载 CMake、配置、编译通过；生成 ELF/map。
- 目标中包含 Bsp/Drv 对应对象；未修改 Logger8 的 CMake 或源文件。
- 若构建出现源工程遗留依赖（旧工程名宏、缺失头文件等），记录下来并单独提给用户，不静默修。

---

### P05 M0 启动链路与最小自检

**目的**：证明「启动 → FreeRTOS → 外设 → 人可见输出」链路正常，完成 M0 验收。

**功能/交付**
- 新建 `Src/App/Inc|Src/app_config.h`、`app_context.h/.c`、`app_tasks` 最小骨架，以及 `Src/Task/...`。按 KICKOFF 在 `Core/Src/main.c` 的 USER CODE 区加入 `App_Init()`（调度器启动前），在 `Core/Src/freertos.c` 的 USER CODE 区加入 `App_Tasks_Create()`；不改 CubeMX 生成区。
- 板级引脚表 `bsp_board.h/.c`：完成 KICKOFF 5.2 的差异修改（PA1/PA2/PA3/PA8/PB6/PB7/PA9/PA10/PB0/PB1/PC13 + 相关常量，去掉 SPI/W25Q64/MPU6050 项）。**修改前单独列出与 Logger8 的差异、原因，等用户同意。**
- 最小可运行功能：TaskUi（100 ms 轮询）驱动 PC13 约 1 Hz 心跳；OLED 初始化并显示 `Scope9`；USART1 115200 输出启动行；不启动 ADC/示波器采样。
- 初始化顺序注意：避免在调度器启动前依赖 HAL tick 的操作被 RTOS 临界区阻塞（参考 Logger8 P2 教训）。

**验证**
- 用户 CLion 编译下载通过，SWD 可连接。
- 上电/复位后：PC13 约 1 Hz 翻转；OLED 显示 `Scope9`；串口助手 115200 收到启动行、无乱码。
- 无 HardFault/复位循环；V1 中的心跳/OLED/串口部分先通过（模式/采样率/阈值显示在后续阶段补齐）。

---

### P06 应用状态、参数与 UI 任务框架

**目的**：建立并发安全的状态/参数/统计模型与 TaskUi 基础，为 M1–M4 提供统一数据面和按键入口。

**功能/交付**
- `app_state.h/.c`：定义 `ScopeParams{trigger_threshold_mv, gen_freq_hz, gen_on, mode}`、`ScopeStats{trig_count, drop_count, uart_err_count}`（名称/字段可按实现微调但语义与 KICKOFF 一致）；`param_mutex`、`state_mutex` 保护快照；临界区不碰 I2C/UART。
- `app_tasks.c`：创建 `wave_queue`（深度 2，每项含 256 个 `uint16_t` mV + len/seq/mode，约 528 B）、`param_mutex`、`state_mutex`；按 KICKOFF 创建 TaskScope（优先级 3、384 word）、TaskComm（2、320 word）、TaskUi（1、320 word）；保留 `defaultTask` 和 IDLE。
- `TaskUi`：100 ms 周期轮询骨架；通过 `drv_button` 接收 PB0/PB1 短按事件（EXTI 回调只置事件/通知，不在 ISR 做 OLED/I2C）；PB0 切换 `mode`、PB1 切换 `gen_on`（此时只更新状态并在 OLED 显示，采样/发生器联动在 P08–P10 接入）；按键消抖由现有 `drv_button` 完成。
- OLED 框架显示 `Scope9`、`MODE:CONT/SINGLE`、`GEN:ON/OFF` 等状态。

**验证**
- 编译下载通过；OLED 每 100 ms 刷新无卡顿。
- 短按 PB0、PB1 各 3 次：每次只切换一次，200 ms 内 OLED 状态变化；没有重复触发（V6 前半）。
- 任务正常运行、无复位；I2C/OLED 仍只由 TaskUi 访问。

---

### P07 POT1/POT2 采样与参数显示

**目的**：用 ADC2 读两路电位器，建立阈值（0–3300 mV）与发生器频率（100–1000 Hz）的可调参数。

**功能/交付**
- CubeMX：ADC2 已配置单 Rank（IN2，PA2/POT1→阈值）；PA3（ADC2_IN3，POT2→频率）保持模拟输入；单次轮询采样，采样时间按 12 MHz ADC 时钟与精度需求设置；与 ADC1（示波器）分开使用。
- 新写 `Src/Bsp/Inc|Src/bsp_pot.h/.c`：运行时用 `HAL_ADC_ConfigChannel` 在 IN2/IN3 间切换，单次轮询读取两路，返回原始值及 mV。
- TaskUi 每 100 ms 采样：阈值映射到 0–3300 mV；POT2 映射到 100–1000 Hz；更新 `param_mutex` 参数快照并在 OLED 显示 `THR:xxxxmV`、`GEN:xxxHz`。
- 初始化默认值、读数饱和/异常处理；不阻塞超过 40 ms（按 KICKOFF 约束）。

**验证**
- 旋 POT1 从最小到最大：OLED `THR` 约 0→3300 mV 连续变化（末尾留一点余量属正常，按实际 3.3 V/ADC 精度记录）。
- 旋 POT2 从最小到最大：OLED `GEN` 约 100→1000 Hz 连续变化。
- 两路互不干扰；ADC2 读取不影响以后 ADC1 采样；V4/V5 的参数显示部分前置验证。

---

### P08 M1 连续采样链路（ADC1 + TIM3 + DMA + VOFA FireWater）

**目的**：打通「定时触发采样 → DMA 双半缓冲 → 任务处理 → 串口 FireWater」的连续链路，完成 M1。

**功能/交付**
- CubeMX：ADC1_IN1（PA1）外部触发源 TIM3_TRGO；TIM3 PSC=71，ARR=999（72 MHz/(72×1000)=1 kHz），TRGO 更新事件；DMA1_Channel1 循环模式，`uint16_t adc_buf[2][256]` 两段缓冲，半满/全满中断；DMA 中断优先级 5（可被 FreeRTOS 的 `FromISR` API 使用，不与高优先级中断冲突）；ADC 采样时间按 KICKOFF（55.5 cycles，12 MHz ADC 时钟，10 kHz 余量足够）。
- 新写 `Src/Bsp/Inc|Src/bsp_scope_adc.h/.c`：`Init/SetRate/StartContinuous/StartSingle/Stop`；DMA 半满/全满只触发回调/任务通知，不处理数据、不阻塞。
- 新写 `app_scope.h/.c`（ADC 原始值→mV，为触发/帧组装预留接口）、`app_vofa.h/.c`（按 `%u\n` 生成，值域 0–3300 mV）、`task_scope.c`（等任务通知，500 ms 超时；读取已完成半缓冲；转 mV 后入 `wave_queue`；队列满计丢帧）、`task_comm.c`（等队 100 ms；格式化后启动 UART DMA 发送并等待完成，单次发送超时 ≤200 ms；统计 UART 错误）、`app_hal_callback.c`（ADC DMA 半满/全满→`vTaskNotifyGiveFromISR`；UART/I2C DMA 完成/错误与 EXTI→BSP 回调；ISR 极简）。
- ISR 只用 `FromISR` 通知；TaskScope 不等待 UART；TaskComm 不访问 DMA 缓冲；`wave_queue` 深度 2。
- 启动即进入 CONT 1 kHz 模式（SINGLE/TIM1 后续接入）。

**验证**
- 用户 CLion 编译下载后：PA1 接 0 V 或 3.3 V（经 1 kΩ）或外部 100 Hz 方波；VOFA+ 设置为 115200 / FireWater。
- VOFA+ 出现连续波形（0/3300 mV 或方波）；串口助手中每秒约 1000 行 `%u` 数值、无乱码。
- 用调试器/计数确认半满/全满通知按 1 kHz × 256 点节奏触发；TaskScope/TaskComm 栈水位暂未测量，P12 统一检查。
- 对应 F2；V2 前半（PA8 回接/V2 全项在 P10 复核）。

**依赖/注意**
- P08 的 DMA 缓冲所有权仅 TaskScope；后续 P09 切 SINGLE 10 kHz 时需安全停/改定时器/重装 DMA 并清除旧通知，作为 P09 的设计要点。

---

### P09 M2 单次高采样、触发与模式/阈值联动

**目的**：实现 10 kHz 单次 256 点采集、上升沿触发（含 50 mV 回差）和 PB0 模式切换，让触发只发送合格帧。

**功能/交付**
- `bsp_scope_adc` 支持 10 kHz：TIM3 ARR=99；单次采集 256 点（25.6 ms）；`StartSingle/Stop` 和重新启动的安全序列。
- `app_scope` 实现触发判定：上升沿 `prev<thr && cur>=thr`，带 50 mV 回差，阈值 0–3300 mV；单次模式采集一帧后，仅当满足触发才入 `wave_queue`，否则重采；等待触发不阻塞调度器；可被模式切换/停止打断。
- PB0：切换 CONT ↔ SINGLE；切换时停止原采样、更新 TIM3 速率/DMA、清空旧通知，再按新模式启动；TaskUi 更新 OLED `MODE`/`SR`/`THR`/`TRIG`。
- 从 `param_mutex` 读取最新阈值快照；阈值高于信号峰值时在 SINGLE 模式持续等待、不发送帧。
- 触发次数 `TRIG` 只在成功触发一帧时加 1；统计经 `state_mutex` 更新。

**验证**
- 用外部/手动 100 Hz 方波接入 PA1（P10 回接后再做最终复核）：SINGLE 10 kHz 下抓到一帧 256 点，高电平约 50 点、低电平约 50 点（10 kHz÷100 Hz=100 点/周期）。
- 旋转 POT1 改变阈值：阈值调到高于峰值后 SINGLE 不再触发；调低后恢复触发；OLED `THR` 0–3300 mV 变化。
- OLED `TRIG` 计数随成功触发递增；PB0 每次短按只切换一次 CONT↔SINGLE；模式切换时无卡死/无残留旧帧。
- 对应 F3、F4 前半、F6 模式部分；V3、V4 前半。

**依赖/注意**
- 若测试发现 DMA 重装/停止时序有问题，先报告现象与寄存器/计数依据，不擅自改引脚或规划。

---

### P10 M3 信号发生器与回接自测

**目的**：在 PA8 输出 100–1000 Hz、50% 方波作为标准自测源，完成信号发生器功能并回接 PA1 验证前两步。

**功能/交付**
- CubeMX：TIM1_CH1 PWM，PA8 复用推挽；TIM1 PSC=71，ARR 取 9999（100 Hz）–999（1000 Hz）；CubeMX 当前初始 ARR=999/Pulse=499（1000 Hz）；比较值设为 `(ARR+1)/2`（50%）。
- 新写 `Src/Drv/Inc|Src/drv_pwm_gen.h/.c`：初始化、设置频率（100–1000 Hz 限幅）、开、关；关闭时 PA8 输出确定状态（详见实现前确认：TIM1 停止并使输出为低/无方波）。
- PB1 切换 `gen_on`；POT2 经 `param_mutex` 更新频率；TaskUi 在 100 ms 周期内更新 PWM 和 OLED `GEN:xxxHz ON/OFF`；仅在参数变化时更新 ARR/CCR，避免无谓重配。

**验证**
- V5：SINGLE 10 kHz 保持；PB1 开；旋 POT2 最小→最大，OLED `GEN` 约 100→1000 Hz；回接 PA1 时 VOFA+ 周期约 100 点/周期→10 点/周期；PB1 关时 PA1 无方波、OLED 显示 OFF。
- V2：PB1 开发 100 Hz + 1 kΩ PA8 接 PA1；PB0 切 CONT；VOFA+ 显示 100 Hz 方波（周期约 10 ms、幅度约 0–3300 mV）；串口助手约 1000 行/秒。
- V4 全项：PA8 经 1 kΩ+1 kΩ 分压到约 1.65 V 接 PA1；POT1 使阈值 0/中间/3300 mV 连续变化；阈值 2500 mV 时 SINGLE 不再触发，降到 800 mV 后恢复触发。
- 对应 F5、V2、V4、V5；F3 的回接复核也在本阶段完成。

**依赖/注意**
- 回接必须串 1 kΩ 限流；禁止 PA8 直接短地或接外部高电压。

---

### P11 运行诊断与完整界面（M4）

**目的**：补齐 F7 的可观测性和 F1/F6 的完整状态显示，让丢帧/UART 错误/触发次数可见，并复核按键与刷新。

**功能/交付**
- 统计链路：TaskScope 队列满丢帧计数（`drop_count`）；TaskComm UART 发送失败/超时计数（`uart_err_count`）；成功触发帧计数（`trig_count`）经 `state_mutex` 更新；计数宽度与回绕策略在实现前定好，且不影响实时采集。
- OLED 完整状态页：`Scope9`、`MODE`、`SR`（1 kHz/10 kHz）、`THR:xxxxmV`、`GEN:xxxHz ON/OFF`、`TRIG`、`DROP`、`UERR`；100 ms 刷新，只由 TaskUi 访问 I2C/OLED；行内容适配 128×64 英文屏。
- 复核按键消抖与单次切换；PB0/PB1 任何模式下 ≤200 ms 反映且不重复触发；评估 UART 错误路径（发送超时/错误返回）不会阻塞采集。
- 保留 PC13 约 1 Hz 心跳；`defaultTask` 仍为空转；不引入未计划外设。

**验证**
- V1 全项：PC13 约 1 Hz；OLED 出现 `Scope9` 及模式/采样率/阈值；115200 串口 1 s 内输出数字行、无乱码。
- V6 全项：PB0/PB1 各短按 3 次，每次只切换一次；PB0 CONT→SINGLE→CONT；200 ms 内状态变化；一次短按不重复切换。
- V7 前半：CONT 100 Hz 自测下 OLED `DROP=0`、`UERR=0`、`TRIG` 正常累计；PC13 1 Hz；波形连续。

---

### P12 资源水位与 5 min 稳定性（M5）

**目的**：用实测数据验证 RAM/栈预算和 5 分钟连续运行稳定性，完成 V7。

**功能/交付**
- 增加受控诊断手段（仅在需要时）：任务栈高水位（如 `uxTaskGetStackHighWaterMark`）、剩余堆（`xPortGetFreeHeapSize`）通过 OLED 或串口调试输出；`configCHECK_FOR_STACK_OVERFLOW=2` 与必要 hook 按 CubeMX 配置核对。
- 记录每个任务栈水位与剩余堆；核对 KICKOFF 的 RAM 预算（20 KB）：heap 10240 + DMA 1024 + OLED ~1040 + UART TX/RX DMA 缓冲（TX 约 0.5 KB + RX 128 B）+ Timer 任务静态栈约 1 KB + 其他 ≈ 0.5 KB ≈ 14.5 KB；保持剩余堆 ≥1 KB、每任务栈水位 ≥32 word；最终以实测为准。
- 若超预算或水位不足，先汇报实测数据与影响，经用户同意后再调整栈/堆；不放宽验收标准。
- 复核 DMA/ISR 与 FreeRTOS 中断优先级、UART 阻塞上限与任务优先级关系；无 5 min 复位/卡死。

**验证**
- V7 全项：CONT、100 Hz 自测回接、持续 5 min；`DROP=0`、`UERR=0`；PC13 持续约 1 Hz；无复位/卡死；VOFA+ 波形仍连续。
- 栈/堆实测值记录到 `docs/VALIDATION.md`（或 P13 文档）；符合 KICKOFF 阈值。
- 对应 F7、V7。

---

### P13 文档与验收签收（M5）

**目的**：沉淀可复现的构建/接线/操作/验收文档，完成 M5 与项目 9 收尾。

**功能/交付**
- `README.md`：硬件接线表、供电/限流注意、CLion 构建与下载步骤（用户执行）、VOFA+ 设置（115200/FireWater）、串口助手兼容说明、功能操作说明、常见故障排查。
- `docs/VALIDATION.md`：V1–V7 用户实测记录（日期、步骤、结果、备注）、栈/堆水位记录、DMA/ISR 检查记录；F1–F7 与 V1–V7 对应关系。
- 本 `PROJECT_09_WORKPLAN.md` 追加各阶段完成记录（按需，不虚构未做的验证）。
- 经用户确认后：提交最终 Git commit，创建验收 tag（如 `v1.0.0-scope9`）；如发现缺陷需改代码，仍按第 0 条单独申请。
- 可选 RC 滤波说明只作为扩展注明，不作为验收项（套件无电容）。

**验证**
- README 中的构建/接线/操作步骤与实际工程一致；VALIDATION 中 V1–V7 全部有用户确认记录且全部通过。
- `git status` 干净、最终提交/tag 可查；未改动其他工程。
- 满足 KICKOFF「通过标准」后可进入项目 10。

---

## 5. 里程碑与阶段对应

| 里程碑 | 包含阶段 | 完成标志 |
|---|---|---|
| M0 工程基线 | P01–P05 | 工程可构建下载；FreeRTOS 运行；心跳/OLED `Scope9`/串口启动行可见 |
| M1 连续链路 | P08（P06/P07 预备） | ADC1+TIM3+DMA 1 kHz 连续，VOFA+ 波形、串口数字行 |
| M2 单次与触发 | P09（P07 支撑） | 10 kHz 256 点单次、阈值/触发、PB0 模式、OLED `TRIG` |
| M3 信号发生器 | P10 | PA8 100–1000 Hz 50%，POT2/PB1，回接验证 V2/V4/V5 |
| M4 界面与诊断 | P11 | 完整 OLED 状态、消抖、`DROP/UERR/TRIG` 显示 |
| M5 收尾验证 | P12–P13 | 资源水位、5 min、V1–V7 全过、README/VALIDATION/tag |

## 6. 计划维护

- 本计划不改变 KICKOFF 中的功能 F1–F7、验收 V1–V7、引脚分配、复用清单与任务划分；如需调整，先与用户确认。
- 每阶段开始前按 AGENTS.md 说明将改哪些文件、为什么、怎么做，得到明确同意后动手；每阶段结束后在对话里汇报现象/结果/下一步，并可在本文件末尾追加「阶段完成记录」。
- 任何跨工程复制文件先原样复制并 `git diff --no-index --quiet` 校验为 0；任何修改都必须能追溯到用户的明确同意。

## 7. 阶段进度记录

| 阶段 | 状态 | 记录 |
|---|---|---|
| P01 | 完成 | 基线已建立，历史提交包括 `359d3db`、`9ff210c`、`c86eb4f` |
| P02 | 完成 | CubeMX 基础配置与编译下载基线已通过；EXTI 优先级 5、TIM1 PSC=71 已确认 |
| P03 | 完成 | 5.1 五组原样文件校验通过；`bsp_board` 已按 Scope9 改造；实际 DMA 驱动为 `bsp_usart_dma`/`bsp_i2c_dma`（用户新建） |
| P04 | 完成 | CMake 已接入 Bsp/Drv/Task，编译下载通过；`Src/App` 尚未创建 |
| P05 | 进行中 | OLED(I2C DMA) 与 USART1 DMA 最小自检通过（用户确认）；待补 PC13 1 Hz 心跳、TaskUi 100 ms 轮询、OLED `Scope9` 和串口启动行 |
