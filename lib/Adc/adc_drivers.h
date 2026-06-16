#ifndef ADC_DRIVERS_H
#define ADC_DRIVERS_H

#include <stdint.h>
#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

void ADC_Init(void);
uint16_t ADC_Read(uint32_t channel);
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc);

#ifdef __cplusplus
}
#endif

#endif // ADC_DRIVERS_H