//
// Created by wangm on 2026/12/27.
//

#ifndef SCOPE9_F103_BSP_I2C_DMA_H
#define SCOPE9_F103_BSP_I2C_DMA_H
#include "stm32f1xx_hal.h"

_Bool Bsp_I2cDma_Init(I2C_HandleTypeDef* hi2c);

HAL_StatusTypeDef Bsp_I2cDma_IsDeviceReady(uint16_t address);
HAL_StatusTypeDef Bsp_I2cDma_TransmitDMA(uint16_t address, uint8_t* data, uint32_t size, uint32_t timeout);
HAL_StatusTypeDef Bsp_I2cDma_Transmit(uint16_t address, uint8_t* data, uint32_t size, uint32_t timeout);
HAL_StatusTypeDef Bsp_I2cDma_Receive(uint16_t address, uint8_t* data, uint32_t size, uint32_t timeout);
HAL_StatusTypeDef Bsp_I2cDma_MemReceive(uint16_t dev_address, uint16_t mem_address, uint16_t mem_add_size,
                                        uint8_t* data, uint32_t size, uint32_t timeout);

/**
 * 中断中调用,  通知发送已完成;
 * @param success 传输成功 / 失败;
 */
void Bsp_I2cDma_DataTransmitEndNotifyISR(_Bool success);
void Bsp_I2cDma_Rest();
#endif //SCOPE9_F103_BSP_I2C_DMA_H
