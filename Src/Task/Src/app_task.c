//
// Created by wangm on 2026/12/29.
//

#include "app_task.h"

#include "bsp_i2c_dma.h"
#include "bsp_usart_dma.h"
#include "drv_oled.h"
#include "FreeRTOS.h"
#include "i2c.h"
#include "task.h"
#include "usart.h"


// ---------------------------------------- public ----------------------------------------


void App_Task_Create(void) {
    xTaskCreate(TaskComm, "TaskComm", 320,NULL, 2,NULL);
    xTaskCreate(TaskUi, "TaskUi", 320,NULL, 1,NULL);
}

// ---------------------------------------- private ----------------------------------------
