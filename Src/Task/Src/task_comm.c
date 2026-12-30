//
// Created by wangm on 2026/12/29.
//

#include <stdio.h>

#include "app_task.h"
#include "app_config.h"
#include "bsp_usart_dma.h"
#include "FreeRTOS.h"
#include "task.h"

// ---------------------------------------- public ----------------------------------------


void TaskComm(void *argument) {
    do{
        static char str[] = APP_BOOT_BANNER;
        Bsp_UsartDma_Transmit((uint8_t*) str, sizeof(str) - 1, 20);
    } while (0);

    size_t num = 0;
    char str[10];
    while (1){
        int n = snprintf(str, sizeof(str), "%u", num);
        str[n] = '\n';
        Bsp_UsartDma_Transmit((uint8_t*) str, n + 1, 20);
        num++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    vTaskDelete(NULL);
}



// ---------------------------------------- private ----------------------------------------
