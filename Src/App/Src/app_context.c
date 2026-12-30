//
// Created by wangm on 2026/12/29.
//

#include "../Inc/app_context.h"
#include "i2c.h"
#include "usart.h"
#include <stdbool.h>
#include "app_config.h"
#include "bsp_board.h"
#include "bsp_i2c_dma.h"
#include "bsp_usart_dma.h"
#include "drv_oled.h"
#include "drv_led.h"
// ---------------------------------------- static ----------------------------------------
static App_SelfTestStatus s_self_test;
static DRV_Oled s_oled;
static DRV_LedOnOff s_led;

// ---------------------------------------- public ----------------------------------------

void App_Init(void) {
    /* 只检查 bsp_board 引脚表本身（空脚、重复脚），不访问外设寄存器。 */
    s_self_test.board_ok = Board_SelfCheck() == 0;

    s_self_test.usart_ready = Bsp_UsartDma_Init(&huart1);

    s_self_test.i2c_ready = Bsp_I2cDma_Init(&hi2c1);

    DRV_LedOnOff_Init(&s_led, Board_Port(BOARD_SIG_LED), Board_PinOf(BOARD_SIG_LED),BOARD_LED_ON_STATE);
}

App_SelfTestStatus *GetsSelfTest(void) { return &s_self_test; }
DRV_Oled *App_GetOled(void) { return &s_oled; }
DRV_LedOnOff *App_GetLed(void) { return &s_led; }


// ---------------------------------------- private ----------------------------------------
