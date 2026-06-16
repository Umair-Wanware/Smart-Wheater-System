#ifndef I2C_DRIVERS_H
#define I2C_DRIVERS_H

#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

void I2C_Init(void);
HAL_StatusTypeDef I2C_SendData(uint16_t devAddress, uint8_t* data, uint16_t size);
HAL_StatusTypeDef I2C_ReceiveData(uint16_t devAddress, uint8_t* data, uint16_t size);
void HAL_I2C_MspInit(I2C_HandleTypeDef* hi2c);

#ifdef __cplusplus
}
#endif

#endif