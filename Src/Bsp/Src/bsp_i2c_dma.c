//
// Created by wangm on 2026/12/27.
//

#include "bsp_i2c_dma.h"
#include <stdbool.h>
#include "FreeRTOS.h"
#include "semphr.h"

typedef struct I2CWorkTypeDef {
    uint32_t size;
    uint16_t drv_address;
    uint16_t mem_address;
    uint16_t mem_add_size;
    uint8_t *data;
} I2CWorkTypeDef;

static StaticSemaphore_t s_mutex_buffer;
static SemaphoreHandle_t s_mutex = NULL;
static StaticSemaphore_t s_semaphore_buffer;
static SemaphoreHandle_t s_semaphore;

static I2C_HandleTypeDef *s_hi2c;
static _Bool Lock(SemaphoreHandle_t mutex);
static void Unlock(SemaphoreHandle_t mutex);
static _Bool Wait(SemaphoreHandle_t signal, uint32_t timeout);
static HAL_StatusTypeDef BusWork(HAL_StatusTypeDef (*work_function)(I2CWorkTypeDef const *data),
                                 I2CWorkTypeDef const *data,
                                 uint32_t timeout);
static HAL_StatusTypeDef Transmit(I2CWorkTypeDef const *data);
static HAL_StatusTypeDef Receive(I2CWorkTypeDef const *data);
static HAL_StatusTypeDef MemRead(I2CWorkTypeDef const *data);

HAL_StatusTypeDef s_result;
uint32_t s_error;
// ---------------------------------------- public ----------------------------------------

bool Bsp_I2cDma_Init(I2C_HandleTypeDef *hi2c) {
    if (hi2c == NULL){ return false; }

    if (s_mutex == NULL){ s_mutex = xSemaphoreCreateMutexStatic(&s_mutex_buffer); }
    if (s_semaphore == NULL){ s_semaphore = xSemaphoreCreateBinaryStatic(&s_semaphore_buffer); }

    s_hi2c = hi2c;
    return true;
}

HAL_StatusTypeDef Bsp_I2cDma_IsDeviceReady(uint16_t address) {
    if (s_hi2c == NULL){ return HAL_ERROR; }

    Lock(s_mutex);
    HAL_StatusTypeDef st = HAL_I2C_IsDeviceReady(s_hi2c, address, 5, 10);
    Unlock(s_mutex);
    return st;
}

HAL_StatusTypeDef Bsp_I2cDma_TransmitDMA(uint16_t address, uint8_t *data, uint32_t size, uint32_t timeout) {
    I2CWorkTypeDef type_def = {
        .drv_address = address,
        .data = data,
        .size = size,
    };
    return BusWork(Transmit, &type_def, timeout);
}

HAL_StatusTypeDef Bsp_I2cDma_Transmit(uint16_t address, uint8_t *data, uint32_t size, uint32_t timeout) {
    return HAL_I2C_Master_Transmit(s_hi2c, address, data, size, timeout);
}

HAL_StatusTypeDef Bsp_I2cDma_Receive(uint16_t address, uint8_t *data, uint32_t size, uint32_t timeout) {
    I2CWorkTypeDef type_def = {
        .drv_address = address,
        .data = data,
        .size = size,
    };
    return BusWork(Receive, &type_def, timeout);
}

HAL_StatusTypeDef Bsp_I2cDma_MemReceive(uint16_t dev_address, uint16_t mem_address, uint16_t mem_add_size,
                                        uint8_t *data, uint32_t size, uint32_t timeout) {
    I2CWorkTypeDef type_def = {
        .drv_address = dev_address,
        .mem_address = mem_address,
        .mem_add_size = mem_add_size,
        .data = data,
        .size = size,
    };
    return BusWork(MemRead, &type_def, timeout);
}

void Bsp_I2cDma_DataTransmitEndNotifyISR(bool success) {
    BaseType_t xWoken = pdFALSE;
    s_result = success ? HAL_OK : HAL_ERROR;
    if (!success){
        s_error = HAL_I2C_GetError(s_hi2c);
    }
    xSemaphoreGiveFromISR(s_semaphore, &xWoken);
    portYIELD_FROM_ISR(xWoken);
}

void Bsp_I2cDma_Rest() {
    HAL_I2C_DeInit(s_hi2c);
    HAL_I2C_Init(s_hi2c);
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

static HAL_StatusTypeDef BusWork(HAL_StatusTypeDef (*work_function)(I2CWorkTypeDef const *data),
                                 I2CWorkTypeDef const *data,
                                 uint32_t timeout) {
    SemaphoreHandle_t mutex = s_mutex;
    SemaphoreHandle_t signal = s_semaphore;
    if (s_hi2c == NULL){ return HAL_ERROR; }
    if (!Lock(mutex)){ return HAL_ERROR; } // 上锁;
    s_result = HAL_BUSY;

    HAL_StatusTypeDef st = work_function(data);

    if (st != HAL_OK){
        Unlock(mutex);
        return st;
    }
    if (!Wait(signal, timeout)){
        Unlock(mutex);
        return HAL_TIMEOUT;
    }
    st = s_result;
    Unlock(mutex);

    return st;
}

HAL_StatusTypeDef Transmit(I2CWorkTypeDef const *data) {
    return HAL_I2C_Master_Transmit_DMA(s_hi2c, data->drv_address, data->data, data->size);
}

HAL_StatusTypeDef Receive(I2CWorkTypeDef const *data) {
    return HAL_I2C_Master_Receive_DMA(s_hi2c, data->drv_address, data->data, data->size);
}

HAL_StatusTypeDef MemRead(I2CWorkTypeDef const *data) {
    return HAL_I2C_Mem_Read_DMA(s_hi2c, data->drv_address, data->mem_address, data->mem_add_size, data->data,
                                data->size);
}

// ---------------------------------------- callback ----------------------------------------

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c) {
    if (hi2c == s_hi2c){
        Bsp_I2cDma_DataTransmitEndNotifyISR(true);
    }
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c) {
    if (hi2c == s_hi2c){
        Bsp_I2cDma_DataTransmitEndNotifyISR(false);
    }
}
