//
// Created by wangm on 2026/12/28.
//

#include "bsp_usart_dma.h"

#include <stdbool.h>

#include "FreeRTOS.h"
#include "semphr.h"
#include "usart.h"

static StaticSemaphore_t s_tx_mutex_buffer;
static SemaphoreHandle_t s_tx_mutex = NULL;
static StaticSemaphore_t s_tx_semaphore_buffer;
static SemaphoreHandle_t s_tx_semaphore;

static StaticSemaphore_t s_rx_mutex_buffer;
static SemaphoreHandle_t s_rx_mutex = NULL;
static StaticSemaphore_t s_rx_semaphore_buffer;
static SemaphoreHandle_t s_rx_semaphore;

static UART_HandleTypeDef *s_huart;

static _Bool Lock(SemaphoreHandle_t mutex);
static void Unlock(SemaphoreHandle_t mutex);
static _Bool Wait(SemaphoreHandle_t signal, uint32_t timeout);
static HAL_StatusTypeDef BusWork(uint8_t *data, uint32_t size, uint32_t timeout, _Bool is_transmit);

HAL_StatusTypeDef s_tx_result;
HAL_StatusTypeDef s_rx_result;
uint32_t s_tx_error;
uint32_t s_rx_error;
_Bool s_tx_active;
_Bool s_rx_active;
// ---------------------------------------- public ----------------------------------------

_Bool Bsp_UsartDma_Init(UART_HandleTypeDef *huart) {
    if (huart == NULL){ return false; }

    if (s_tx_mutex == NULL){ s_tx_mutex = xSemaphoreCreateMutexStatic(&s_tx_mutex_buffer); }
    if (s_tx_semaphore == NULL){ s_tx_semaphore = xSemaphoreCreateBinaryStatic(&s_tx_semaphore_buffer); }
    if (s_rx_mutex == NULL){ s_rx_mutex = xSemaphoreCreateMutexStatic(&s_rx_mutex_buffer); }
    if (s_rx_semaphore == NULL){ s_rx_semaphore = xSemaphoreCreateBinaryStatic(&s_rx_semaphore_buffer); }

    s_huart = huart;
    return true;
}

HAL_StatusTypeDef Bsp_UsartDma_Transmit(uint8_t *data, uint32_t size, uint32_t timeout) {
    return BusWork(data, size, timeout, true);
}

HAL_StatusTypeDef Bsp_UsartDma_Receive(uint8_t *data, uint32_t size, uint32_t timeout) {
    return BusWork(data, size, timeout, false);
}

void Bsp_UsartDma_TransmitEndNotifyISR(bool success) {
    BaseType_t xWoken = pdFALSE;
    s_tx_result = success ? HAL_OK : HAL_ERROR;
    if (!success){
        s_tx_error = HAL_UART_GetError(s_huart);
    }
    xSemaphoreGiveFromISR(s_tx_semaphore, &xWoken);
    portYIELD_FROM_ISR(xWoken);
}

void Bsp_UsartDma_ReceiveEndNotifyISR(bool success) {
    BaseType_t xWoken = pdFALSE;
    s_rx_result = success ? HAL_OK : HAL_ERROR;
    if (!success){
        s_rx_error = HAL_UART_GetError(s_huart);
    }
    xSemaphoreGiveFromISR(s_rx_semaphore, &xWoken);
    portYIELD_FROM_ISR(xWoken);
}

// ---------------------------------------- private ----------------------------------------
static _Bool Lock(SemaphoreHandle_t mutex) {
    return xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE;
}

void Unlock(SemaphoreHandle_t mutex) {
    xSemaphoreGive(mutex);
}

bool Wait(SemaphoreHandle_t signal, uint32_t timeout) {
    return xSemaphoreTake(signal, pdMS_TO_TICKS(timeout)) == pdTRUE;
}

static HAL_StatusTypeDef BusWork(uint8_t *data, uint32_t size, uint32_t timeout, _Bool is_transmit) {
    SemaphoreHandle_t mutex;
    SemaphoreHandle_t signal;
    HAL_StatusTypeDef *result;
    _Bool *active;
    if (is_transmit){
        mutex = s_tx_mutex;
        signal = s_tx_semaphore;
        result = &s_tx_result;
        active = &s_tx_active;
    } else{
        mutex = s_rx_mutex;
        signal = s_rx_semaphore;
        result = &s_rx_result;
        active = &s_rx_active;
    }

    if (s_huart == NULL){ return HAL_ERROR; }
    if (!Lock(mutex)){ return HAL_ERROR; } // 上锁;
    *result = HAL_BUSY;
    HAL_StatusTypeDef st;
    if (is_transmit){
        st = HAL_UART_Transmit_DMA(s_huart, data, size);
    } else{
        st = HAL_UART_Receive_DMA(s_huart, data, size);
    }

    if (st != HAL_OK){
        Unlock(mutex);
        return st;
    }

    *active = true;
    _Bool success = Wait(signal, timeout);
    *active = false;
    st = success ? *result : HAL_TIMEOUT;
    Unlock(mutex);
    return st;
}

// ---------------------------------------- callback ----------------------------------------

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == s_huart){
        Bsp_UsartDma_TransmitEndNotifyISR(true);
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == s_huart){
        Bsp_UsartDma_ReceiveEndNotifyISR(true);
    }
}


void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
    if (huart == s_huart){
        uint32_t err = HAL_UART_GetError(huart);

        if (err & (HAL_UART_ERROR_PE | HAL_UART_ERROR_NE | HAL_UART_ERROR_FE | HAL_UART_ERROR_ORE)){
            // 接收线路错误
            Bsp_UsartDma_ReceiveEndNotifyISR(false);
        }
        if (err & HAL_UART_ERROR_DMA){
            // HAL_UART_ERROR_DMA  可能会将收发的dma都打断;
            if (s_tx_active && huart->gState == HAL_UART_STATE_READY){
                Bsp_UsartDma_TransmitEndNotifyISR(false);
            }
            if (s_rx_active && huart->RxState == HAL_UART_STATE_READY){
                Bsp_UsartDma_ReceiveEndNotifyISR(false);
            }
        }
    }
}
