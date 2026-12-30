//
// Created by wangm on 2026/12/29.
//

#include "app_config.h"
#include "app_task.h"
#include "app_context.h"
#include "bsp_board.h"
#include "drv_led.h"
#include "drv_oled.h"
#include "FreeRTOS.h"
#include "task.h"


static _Bool s_blink = true;
static void OnBoardLedBlink(); // led 闪烁;
static void OledUpdate();
// ---------------------------------------- public ----------------------------------------

void TaskUi(void *argument) {
    GetsSelfTest()->oled_ready = DRV_Oled_Init(App_GetOled(), &hi2c1,BOARD_OLED_I2C_ADDR_8BIT) == HAL_OK;
    while (1){
        if (s_blink){
            // OnBoardLedBlink();
        }
        OledUpdate();
        vTaskDelay(APP_TASK_UI_REFRESH_PERIOD_MS);
    }
    vTaskDelete(NULL);
}


void App_CloseLedBlink(void) {
    s_blink = false;
    DRV_LedOnOff_On(App_GetLed());
}

// ---------------------------------------- private ----------------------------------------
static void OnBoardLedBlink() {
    static int count = 0;
    static int n = APP_LED_HEARTBEAT_PERIOD_MS / APP_TASK_UI_REFRESH_PERIOD_MS;
    if (count == 0){ DRV_LedOnOff_Off(App_GetLed()); }
    if (count == n){ DRV_LedOnOff_On(App_GetLed()); }
    count++;
    count %= 2 * n;
}

static void OledUpdate() {
    if (!GetsSelfTest()->oled_ready){ return; }
    DRV_Oled_Printf(App_GetOled(), 1, "Scope9");

    static int num = 0;
    static int n = 0;
    ++n;
    n %= 10;
    if (n == 0){
        num++;
        DRV_Oled_Printf(App_GetOled(), 2, "num = %d", num);
    }

    // oled 刷新;  每次刷新1行;
    static int row = 0;
    row %= OLED_PAGE_SIZE;
    DRV_Oled_DrawFrameRow(App_GetOled(), row);
    row++;
}
