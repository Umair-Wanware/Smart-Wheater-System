#include "error_handler.hpp"
#include "uart_drivers.h"

void HAL_MspInit(){
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = GPIO_PIN_5;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &gpio);
}
void Error_Handler(const char* msg){
    while(true){
        UART_SendData((msg));
        UART_SendData("\r\n");
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        HAL_Delay(3000);
    }
}