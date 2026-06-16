#pragma once
#include "stm32f1xx_hal.h"
#include <stdint.h>

class BME280
{
public:

    BME280(I2C_HandleTypeDef* i2c,
           uint8_t address = 0x76);

    bool init();

    float readTemperature();
    float readHumidity();
    float readPressure();

private:
    I2C_HandleTypeDef* m_i2c;
    uint16_t m_address;
    int32_t t_fine;
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;

    uint8_t  dig_H1;
    int16_t  dig_H2;
    uint8_t  dig_H3;
    int16_t  dig_H4;
    int16_t  dig_H5;
    int8_t   dig_H6;

private:
    HAL_StatusTypeDef writeReg(uint8_t reg, uint8_t value);
    HAL_StatusTypeDef readReg(uint8_t reg, uint8_t* data, uint16_t size);
    void readCalibrationData();
    void readRawData(int32_t* rawTemp, int32_t* rawPress, int32_t* rawHum);
};