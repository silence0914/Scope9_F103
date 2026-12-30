//
// Created by wangm on 2026/12/29.
//

#ifndef SCOPE9_F103_APP_CONTEXT_H
#define SCOPE9_F103_APP_CONTEXT_H

typedef struct DRV_Oled DRV_Oled;
typedef struct DRV_LedOnOff DRV_LedOnOff;

typedef struct {
    _Bool board_ok;    /* bsp_board 引脚表自检通过 */
    _Bool i2c_ready;   /* I2C 初始化成功 */
    _Bool usart_ready; /* USART 初始化成功 */
    _Bool oled_ready;  /* OLED 在线并且初始化成功 */
} App_SelfTestStatus;

void App_Init(void);

App_SelfTestStatus* GetsSelfTest(void);
DRV_Oled *App_GetOled(void);
DRV_LedOnOff *App_GetLed(void);
#endif //SCOPE9_F103_APP_CONTEXT_H
