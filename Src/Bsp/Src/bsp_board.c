/*
 * bsp_board.c —— 板级引脚表本体（Scope9_F103）
 *
 * 这个文件只有三件事：
 *   1. 把 bsp_board.h 里的 Board_Signal 逐个落到项目 9 的真实引脚上；
 *   2. 按名字反查枚举（调试/配置用）；
 *   3. 自检：确认没有两只信号抢同一只脚。
 *
 * 加一条新信号 = 头文件枚举加一行 + 这里表里加一行。
 * 顺序随意，[BOARD_SIG_xxx] = 的下标会自己对齐。
 */

#include "bsp_board.h"
#include <string.h>

/* ============================================================
 * 表本体：板子“长什么样”的唯一真相
 *
 * 最后一列 name 写成“信号/引脚/外设”，出问题时看串口打印
 * 一眼就能对上原理图。
 *
 * Scope9_F103 说明：
 *   - CubeMX 当前没有生成引脚标签宏，所以直接使用 GPIOA/GPIO_PIN_x 常量；
 *   - PB0/PB1 由 CubeMX 配成上拉 + 下降沿 EXTI，按下接地；
 *   - 本表必须与 CubeMX 生成的 gpio.c / main.c 引脚配置保持一致。
 * ============================================================ */
const Board_PinDef g_board_pins[BOARD_SIG_COUNT] = {
    /* 三路模拟量：PA1 示波器输入、PA2/PA3 两个电位器 */
    [BOARD_SIG_SCOPE_ADC] = {GPIOA, GPIO_PIN_1, BOARD_FUNC_ANALOG, "SCOPE_IN / PA1 / ADC1_IN1"},
    [BOARD_SIG_POT_THR_ADC] = {GPIOA, GPIO_PIN_2, BOARD_FUNC_ANALOG, "POT_THR / PA2 / ADC2_IN2"},
    [BOARD_SIG_POT_FREQ_ADC] = {GPIOA, GPIO_PIN_3, BOARD_FUNC_ANALOG, "POT_FREQ / PA3 / ADC2_IN3"},

    /* 执行器：PA8 发生器 PWM，PC13 板载 LED（低电平亮） */
    [BOARD_SIG_GEN_PWM] = {GPIOA, GPIO_PIN_8, BOARD_FUNC_AF_PWM, "GEN_PWM / PA8 / TIM1_CH1"},
    [BOARD_SIG_LED] = {GPIOC, GPIO_PIN_13, BOARD_FUNC_GPIO_OUT, "LED / PC13 / GPIO_OUT"},

    /* 按键：CubeMX 配成上拉输入 + 下降沿 EXTI，按下接地 */
    [BOARD_SIG_KEY_MODE] = {GPIOB, GPIO_PIN_0, BOARD_FUNC_GPIO_EXTI, "KEY_MODE / PB0 / EXTI0"},
    [BOARD_SIG_KEY_GEN] = {GPIOB, GPIO_PIN_1, BOARD_FUNC_GPIO_EXTI, "KEY_GEN / PB1 / EXTI1"},

    /* I2C1：OLED(0x78) 独占 PB6/PB7 */
    [BOARD_SIG_I2C_SCL] = {GPIOB, GPIO_PIN_6, BOARD_FUNC_AF_I2C, "OLED_SCL / PB6 / I2C1_SCL"},
    [BOARD_SIG_I2C_SDA] = {GPIOB, GPIO_PIN_7, BOARD_FUNC_AF_I2C, "OLED_SDA / PB7 / I2C1_SDA"},

    /* USART1：PA9/PA10 接 CH340，TX/RX 交叉由接线保证 */
    [BOARD_SIG_UART_TX] = {GPIOA, GPIO_PIN_9, BOARD_FUNC_AF_UART, "UART_TX / PA9 / USART1_TX"},
    [BOARD_SIG_UART_RX] = {GPIOA, GPIO_PIN_10, BOARD_FUNC_AF_UART, "UART_RX / PA10 / USART1_RX"},
};

/* ============================================================
 * 按名字反查
 *
 * 主要给“配置表/调试命令”用，例如串口收到 “LED” 时找出对应脚。
 * 名字匹配用 prefix 比较即可，允许传入 "LED / PC13 ..." 全串。
 * ============================================================ */
Board_Signal Board_SigFromName(const char* name) {
    if (name == NULL) {
        return BOARD_SIG_COUNT;
    }
    for (int i = 0; i < (int) BOARD_SIG_COUNT; i++) {
        size_t n = strcspn(g_board_pins[i].name, " /"); /* 取第一段直到空格或斜杠 */
        if (strncmp(name, g_board_pins[i].name, n) == 0) {
            return (Board_Signal) i;
        }
    }
    return BOARD_SIG_COUNT;
}

/* ============================================================
 * 自检
 *
 * 返回 0 = 通过；否则返回第一个有问题信号的 (id + 1)。
 * 在 App_Init() 里调一次，Debug 版构建里有用；
 * Release 版可以直接不调，函数本身很便宜。
 *
 * 检查两项：
 *   - port 非空、pin 非 0（漏填表项会命中这里）；
 *   - 与前面所有项没有引脚重叠（按位与，兼容 pin 是多个位的写法）。
 * ============================================================ */
int Board_SelfCheck(void) {
    if ((int) BOARD_SIG_COUNT == 0) {
        return 0;
    }
    for (int i = 0; i < (int) BOARD_SIG_COUNT; i++) {
        const Board_PinDef* a = &g_board_pins[i];
        if (a->port == NULL || a->pin == 0u) {
            return i + 1;
        }
        for (int j = 0; j < i; j++) {
            const Board_PinDef* b = &g_board_pins[j];
            if (a->port == b->port && (a->pin & b->pin) != 0u) {
                return i + 1;
            }
        }
    }
    return 0;
}
