#include "i2c_drivers.h"
#include "stm32f1xx_hal.h"
#include "error_handler.hpp"
#include <string.h>
#include <stdint.h>

I2C_HandleTypeDef hi2c;

void I2C_Init(){
    hi2c.Instance = I2C1;
    hi2c.Init.ClockSpeed = 400000;
    hi2c.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c.Init.OwnAddress1 = 0;

    HAL_I2C_Init(&hi2c);   
}

HAL_StatusTypeDef I2C_SendData(uint16_t devAddress, uint8_t* data, uint16_t size){
    if(HAL_I2C_IsDeviceReady(&hi2c, devAddress, 3, HAL_MAX_DELAY) != HAL_OK){
        Error_Handler("I2C Device not ready for transmission");
    }
    return HAL_I2C_Master_Transmit_DMA(&hi2c, devAddress, data, size);
}

HAL_StatusTypeDef I2C_ReceiveData(uint16_t devAddress, uint8_t* data, uint16_t size){
    if(HAL_I2C_IsDeviceReady(&hi2c, devAddress, 3, HAL_MAX_DELAY) != HAL_OK){
        Error_Handler("I2C Device not ready for Reception");
    }
    return HAL_I2C_Master_Receive_DMA(&hi2c, devAddress, data, size);
}

void HAL_I2C_MspInit(I2C_HandleTypeDef* hi2c){
    if(hi2c->Instance == I2C1){
        __HAL_RCC_ADC1_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();

        GPIO_InitTypeDef gpio = {0};

        gpio.Pin = GPIO_PIN_6 | GPIO_PIN_7;
        gpio.Mode = GPIO_MODE_AF_OD;
        gpio.Pull = GPIO_PULLUP;
        gpio.Speed = GPIO_SPEED_FREQ_HIGH;

        HAL_GPIO_Init(GPIOB, &gpio);
    }
}