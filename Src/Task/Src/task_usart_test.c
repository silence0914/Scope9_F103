//
// Created by wangm on 2026/12/29.
//
#include "app_task.h"
#include "bsp_board.h"
#include "bsp_usart_dma.h"
#include "drv_oled.h"
#include "FreeRTOS.h"
#include "i2c.h"
#include "task.h"
DRV_Oled oled;

void TaskTest(void *argument) {
    char str[] = "Scope9_F103\n";
    Bsp_UsartDma_Transmit((uint8_t*) str, sizeof(str), 20);
    DRV_Oled_Init(&oled, &hi2c1,BOARD_OLED_I2C_ADDR_8BIT);
    DRV_Oled_Printf(&oled, 2, "hello");
    DRV_Oled_DrawFrameRow(&oled, 2);

    while (1){
        vTaskDelay(pdMS_TO_TICKS(1000));
        Bsp_UsartDma_Transmit((uint8_t*) str, sizeof(str), 20);
    }
    vTaskDelete(NULL);
}
