/*
 * bsp_board.h —— 板级引脚表：Scope9_F103“哪个脚干什么”的唯一描述
 *
 * 本文件源自项目 8（Logger8_F103）的板级引脚表，按项目 9 硬件调整为：
 *   - 示波器输入：PA1（ADC1_IN1）；
 *   - 电位器：PA2（ADC2_IN2，触发阈值）、PA3（ADC2_IN3，发生器频率）；
 *   - 信号发生器：PA8（TIM1_CH1 PWM）；板载 LED：PC13；
 *   - 按键：PB0（模式，EXTI0）、PB1（发生器开关，EXTI1）；
 *   - I2C1：PB6/PB7；USART1：PA9/PA10；
 *   - 不再包含蜂鸣器、SPI/W25Q64、MPU6050 及 LDR/NTC 项。
 *
 * 设计意图：
 *   1. 真实引脚只在 bsp_board.c 里落地；驱动/应用只认信号名 BOARD_SIG_xxx，
 *      换板或调整接线时不必全项目搜索替换。
 *   2. 用“表”而不是一堆 #define，是为了能被遍历：自检引脚重复、调试时打印
 *      整张表、以后自动生成接线图都方便。
 *   3. 这张表只负责“描述”，不负责“初始化”。真正的初始化仍由 CubeMX 生成在
 *      main.c / stm32f1xx_hal_msp.c；改引脚时两边必须同步，否则表与硬件不符。
 *
 * 当前 CubeMX 生成的 main.h 中没有引脚标签宏，因此 bsp_board.c 里直接使用
 * GPIOA/GPIO_PIN_x 等端口常量。如果以后在 CubeMX 里给引脚加上标签，只需改
 * bsp_board.c 这张表，驱动和任务代码不受影响。
 */

#ifndef SCOPE9_F103_BSP_BOARD_H
#define SCOPE9_F103_BSP_BOARD_H

#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "i2c.h"
#include "usart.h"

/* ============================================================
 * 一、信号枚举
 *
 * 按“模拟 / 执行器 / 输入 / 通信”分组，和原理图一栏一栏对得上。
 * 顺序不重要，下面 g_board_pins 用 [BOARD_SIG_xxx] 指定下标。
 * ============================================================ */
typedef enum {
    /* 模拟量：0~3.3 V 直接进 ADC */
    BOARD_SIG_SCOPE_ADC = 0,   /* PA1   ADC1_IN1，示波器输入，采样 55.5 cycles */
    BOARD_SIG_POT_THR_ADC,     /* PA2   ADC2_IN2，触发阈值电位器，55.5 cycles */
    BOARD_SIG_POT_FREQ_ADC,    /* PA3   ADC2_IN3，发生器频率电位器，55.5 cycles */

    /* 执行器 */
    BOARD_SIG_GEN_PWM,         /* PA8   TIM1_CH1 PWM 输出，100~1000 Hz、50% */
    BOARD_SIG_LED,             /* PC13  板载 LED，低电平亮（推挽输出） */

    /* 输入：按键按下接地，CubeMX 配置为上拉 + 下降沿 EXTI */
    BOARD_SIG_KEY_MODE,        /* PB0   CONT/SINGLE 模式切换，EXTI0 */
    BOARD_SIG_KEY_GEN,         /* PB1   信号发生器开关，EXTI1 */

    /* 通信 */
    BOARD_SIG_I2C_SCL,         /* PB6   I2C1_SCL → OLED 0x78 */
    BOARD_SIG_I2C_SDA,         /* PB7   I2C1_SDA → OLED 0x78 */
    BOARD_SIG_UART_TX,         /* PA9   USART1_TX → CH340 */
    BOARD_SIG_UART_RX,         /* PA10  USART1_RX ← CH340 */

    BOARD_SIG_COUNT            /* 必须永远是最后一个，表的大小靠它 */
} Board_Signal;

/* ============================================================
 * 二、引脚用途
 *
 * 只是给“这张表”加一列语义，便于人读和以后做检查
 * （例如核对 PB6 是否真的被配成了 I2C 复用、PA4 是否配成普通输出）。
 * ============================================================ */
typedef enum {
    BOARD_FUNC_GPIO_OUT = 0, /* 普通推挽输出（LED） */
    BOARD_FUNC_GPIO_OD,      /* 开漏输出（保留） */
    BOARD_FUNC_GPIO_EXTI,    /* 外部中断输入（按键） */
    BOARD_FUNC_AF_UART,      /* 串口复用 */
    BOARD_FUNC_AF_I2C,       /* I2C 复用（开漏） */
    BOARD_FUNC_AF_PWM,       /* 定时器 PWM 复用 */
    BOARD_FUNC_ANALOG        /* 模拟输入 */
} Board_Func;

/* ============================================================
 * 三、表项
 *
 * 没有 sig 字段：数组下标就是 Board_Signal，少一个字段就少一处
 * 能写错的地方。代价是 g_board_pins[] 必须按枚举顺序排——
 * 这一点由 bsp_board.c 里的指定初始化（[BOARD_SIG_xxx] = ...）保证。
 * ============================================================ */
typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
    Board_Func func;
    const char* name; /* 调试打印用，建议带上“信号/引脚/外设” */
} Board_PinDef;

/* 表本体在 bsp_board.c 里；这里是声明 */
extern const Board_PinDef g_board_pins[BOARD_SIG_COUNT];

/* ============================================================
 * 四、访问函数（static inline：和宏一样零开销，但有类型检查）
 * ============================================================ */
static inline const Board_PinDef* Board_Def(Board_Signal sig) {
    return &g_board_pins[sig];
}

static inline GPIO_TypeDef* Board_Port(Board_Signal sig) {
    return g_board_pins[sig].port;
}

static inline uint16_t Board_PinOf(Board_Signal sig) {
    return g_board_pins[sig].pin;
}

static inline Board_Func Board_FuncOf(Board_Signal sig) {
    return g_board_pins[sig].func;
}

static inline const char* Board_Name(Board_Signal sig) {
    return g_board_pins[sig].name;
}

/* 信号名 → 枚举（调试/配置表用；找不到返回 BOARD_SIG_COUNT） */
Board_Signal Board_SigFromName(const char* name);

/* ============================================================
 * 五、板级常量
 *
 * 极性、量程这类“这块板特有的数字”集中在这里，
 * 不要散落在各个驱动里，否则改一处忘一处。
 * ============================================================ */
#define BOARD_LED_ON_STATE       GPIO_PIN_RESET /* 板载 LED 低电平亮 */
#define BOARD_KEY_ACTIVE_STATE   GPIO_PIN_RESET /* 按键按下接地，低电平有效 */

/* 按键消抖时间，提供给 DRV_Button_Init 使用 */
#define BOARD_KEY_DEBOUNCE_MS    20u

/* 示波器采样 ADC */
#define BOARD_SCOPE_ADC_INSTANCE       ADC1
#define BOARD_SCOPE_ADC_CHANNEL        ADC_CHANNEL_1  /* PA1 */
#define BOARD_SCOPE_ADC_SAMPLE_CYCLES  55.5f

/* 电位器 ADC（ADC2 单 Rank，运行时在 IN2/IN3 间切换） */
#define BOARD_POT_ADC_INSTANCE          ADC2
#define BOARD_POT_THR_ADC_CHANNEL       ADC_CHANNEL_2  /* PA2 */
#define BOARD_POT_FREQ_ADC_CHANNEL      ADC_CHANNEL_3  /* PA3 */
#define BOARD_POT_ADC_SAMPLE_CYCLES     55.5f

#define BOARD_ADC_MAX            4095u          /* 12 位 ADC 满量程 */
#define BOARD_ADC_VREF_MV        3300u          /* ADC 参考电压 */

/* 定时器：TIM3 触发 ADC1，TIM1 输出发生器 PWM */
#define BOARD_SCOPE_TIM          TIM3
#define BOARD_SCOPE_TIM_PSC      71u
#define BOARD_SCOPE_TIM_ARR      999u           /* CubeMX 当前 1 kHz 触发 */
#define BOARD_GEN_TIM            TIM1
#define BOARD_GEN_TIM_PSC        71u
#define BOARD_GEN_ARR_MIN        999u           /* 对应 1000 Hz */
#define BOARD_GEN_ARR_MAX        9999u          /* 对应 100 Hz */
#define BOARD_HAL_TIMEBASE       TIM4
#define BOARD_HAL_TIMEBASE_PERIOD_US 1000u      /* HAL 时基 1 ms */

/* 电位器参数映射范围 */
#define BOARD_THR_MIN_MV         0u
#define BOARD_THR_MAX_MV         3300u
#define BOARD_THR_HYST_MV        50u
#define BOARD_GEN_FREQ_MIN_HZ    100u
#define BOARD_GEN_FREQ_MAX_HZ    1000u

#define BOARD_OLED_I2C_ADDR_8BIT    0x78u       /* SSD1306，7 位 0x3C */
#define BOARD_UART_BAUDRATE         115200u

/* ============================================================
 * 六、自检
 *
 * 在 App_Init()（调度器启动前）调一次，防止表里两只脚写成同一个：
 *   返回值 0 = 通过；否则返回“出问题的信号 id + 1”（0 留给“通过”）。
 * 只查表和逻辑，不读硬件寄存器。
 * ============================================================ */
int Board_SelfCheck(void);

#endif /* SCOPE9_F103_BSP_BOARD_H */
