#include "uart_drivers.h"
#include "stm32f1xx_hal.h"
#include "error_handler.hpp"
#include <stdint.h>
#include <string.h>

UART_HandleTypeDef huart;

void UART_Init(){
    huart.Instance = USART1;
    huart.Init.BaudRate = 9600;
    huart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart.Init.Mode = USART_MODE_TX_RX;
}

void UART_SendData(const char* data){
    if(HAL_UART_GetState(&huart) != HAL_UART_STATE_READY){
        Error_Handler("UART not ready for Transmission");
    }
    HAL_UART_Transmit_DMA(&huart, (uint8_t*)data, strlen(data));
}

void UART_ReceiveData(const char* data){
    if(HAL_UART_GetState(&huart) != HAL_UART_STATE_READY){
        Error_Handler("UART not ready for Reception");
    }
    HAL_UART_Receive_DMA(&huart, (uint8_t*)data, strlen(data));
}

void HAL_UART_MspInit(UART_HandleTypeDef* huart){
    if(huart->Instance == USART1){
        __HAL_RCC_USART1_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();
        GPIO_InitTypeDef gpio_tx = {0};
        GPIO_InitTypeDef gpio_rx = {0};

        /* USART1 TX -> PA9 */
        gpio_tx.Pin = GPIO_PIN_9;
        gpio_tx.Mode = GPIO_MODE_AF_PP;
        gpio_tx.Pull = GPIO_NOPULL;
        gpio_tx.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &gpio_tx);

        /* USART1 RX -> PA10 */
        gpio_rx.Pin = GPIO_PIN_10;
        gpio_rx.Mode = GPIO_MODE_INPUT;
        gpio_rx.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &gpio_rx);
    }
}