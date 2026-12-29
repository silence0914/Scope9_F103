//
// Created by wangm on 2026/12/28.
//

#ifndef SCOPE9_F103_BSP_USART_DMA_H
#define SCOPE9_F103_BSP_USART_DMA_H
#include "stm32f1xx_hal.h"

_Bool Bsp_UsartDma_Init(UART_HandleTypeDef* huart);

HAL_StatusTypeDef Bsp_UsartDma_Transmit(uint8_t* data, uint32_t size, uint32_t timeout);
HAL_StatusTypeDef Bsp_UsartDma_Receive(uint8_t* data, uint32_t size, uint32_t timeout);

void Bsp_UsartDma_TransmitEndNotifyISR(_Bool success);
void Bsp_UsartDma_ReceiveEndNotifyISR(_Bool success);


#endif //SCOPE9_F103_BSP_USART_DMA_H
