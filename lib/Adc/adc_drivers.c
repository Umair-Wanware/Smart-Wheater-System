#include "adc_drivers.h"
#include "stm32f1xx_hal.h"
#include "stdint.h"
#include "error_handler.hpp"

ADC_HandleTypeDef hadc;

void ADC_Init(){
    hadc.Instance = ADC1;
    hadc.Init.ContinuousConvMode = DISABLE;
    hadc.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc.Init.DiscontinuousConvMode = DISABLE;
    hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc.Init.NbrOfConversion = 3;

    if(HAL_ADC_Init(&hadc) != HAL_OK){
        Error_Handler("ADC Initialization Failed");
    }
    HAL_ADCEx_Calibration_Start(&hadc);
}

uint16_t ADC_Read(uint32_t channel){
    ADC_ChannelConfTypeDef gpio = {0};
    gpio.Channel = channel;
    gpio.Rank = ADC_REGULAR_RANK_1;
    gpio.SamplingTime = ADC_SAMPLETIME_28CYCLES_5;

    if(HAL_ADC_ConfigChannel(&hadc, &gpio) != HAL_OK){
        Error_Handler("ADC Channel Configuration Failed");
    }

    if(HAL_ADC_Start(&hadc) || HAL_ADC_PollForConversion(&hadc, 10) != HAL_OK){
        Error_Handler("ADC Start or Polling Failed");
    }
    uint16_t adcValue = HAL_ADC_GetValue(&hadc);
    return adcValue;
}

void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc){
    if(hadc->Instance == ADC1){
        __HAL_RCC_ADC1_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();

        GPIO_InitTypeDef gpio = {0};
        gpio.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2;
        gpio.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(GPIOA, &gpio);        
    }
}