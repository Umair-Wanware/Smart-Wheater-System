#include "bme280.hpp"

#define BME280_CHIP_ID_REG    0xD0
#define BME280_CTRL_HUM       0xF2
#define BME280_CTRL_MEAS      0xF4
#define BME280_CONFIG         0xF5
#define BME280_PRESS_MSB      0xF7
#define BME280_CHIP_ID        0x60

BME280::BME280(I2C_HandleTypeDef* i2c,
               uint8_t address)
{
    m_i2c = i2c;
    m_address = address << 1;
}

HAL_StatusTypeDef BME280::writeReg(uint8_t reg,
                                   uint8_t value)
{
    return HAL_I2C_Mem_Write(
        m_i2c,
        m_address,
        reg,
        I2C_MEMADD_SIZE_8BIT,
        &value,
        1,
        HAL_MAX_DELAY
    );
}

HAL_StatusTypeDef BME280::readReg(uint8_t reg,
                                  uint8_t* data,
                                  uint16_t size)
{
    return HAL_I2C_Mem_Read(
        m_i2c,
        m_address,
        reg,
        I2C_MEMADD_SIZE_8BIT,
        data,
        size,
        HAL_MAX_DELAY
    );
}

bool BME280::init()
{
    uint8_t chipID = 0;

    readReg(BME280_CHIP_ID_REG, &chipID, 1);

    if(chipID != BME280_CHIP_ID)
    {
        return false;
    }

    readCalibrationData();

    /* Humidity Oversampling x1 */
    writeReg(BME280_CTRL_HUM, 0x01);

    /* Temp x1, Pressure x1, Normal Mode */
    writeReg(BME280_CTRL_MEAS, 0x27);

    /* Config */
    writeReg(BME280_CONFIG, 0xA0);

    return true;
}

void BME280::readCalibrationData()
{
    uint8_t calib1[24];
    uint8_t calib2[1];
    uint8_t calib3[7];

    readReg(0x88, calib1, 24);
    readReg(0xA1, calib2, 1);
    readReg(0xE1, calib3, 7);

    dig_T1 = (calib1[1] << 8) | calib1[0];
    dig_T2 = (calib1[3] << 8) | calib1[2];
    dig_T3 = (calib1[5] << 8) | calib1[4];

    dig_P1 = (calib1[7] << 8) | calib1[6];
    dig_P2 = (calib1[9] << 8) | calib1[8];
    dig_P3 = (calib1[11] << 8) | calib1[10];
    dig_P4 = (calib1[13] << 8) | calib1[12];
    dig_P5 = (calib1[15] << 8) | calib1[14];
    dig_P6 = (calib1[17] << 8) | calib1[16];
    dig_P7 = (calib1[19] << 8) | calib1[18];
    dig_P8 = (calib1[21] << 8) | calib1[20];
    dig_P9 = (calib1[23] << 8) | calib1[22];

    dig_H1 = calib2[0];

    dig_H2 = (calib3[1] << 8) | calib3[0];
    dig_H3 = calib3[2];

    dig_H4 = (calib3[3] << 4) | (calib3[4] & 0x0F);
    dig_H5 = (calib3[5] << 4) | (calib3[4] >> 4);

    dig_H6 = calib3[6];
}

void BME280::readRawData(int32_t* rawTemp,
                         int32_t* rawPress,
                         int32_t* rawHum)
{
    uint8_t data[8];

    readReg(BME280_PRESS_MSB, data, 8);

    *rawPress =
        ((uint32_t)data[0] << 12) |
        ((uint32_t)data[1] << 4)  |
        ((uint32_t)data[2] >> 4);

    *rawTemp =
        ((uint32_t)data[3] << 12) |
        ((uint32_t)data[4] << 4)  |
        ((uint32_t)data[5] >> 4);

    *rawHum =
        ((uint32_t)data[6] << 8) |
        (uint32_t)data[7];
}

float BME280::readTemperature()
{
    int32_t rawTemp;
    int32_t rawPress;
    int32_t rawHum;

    readRawData(&rawTemp, &rawPress, &rawHum);

    int32_t var1, var2;

    var1 =
        ((((rawTemp >> 3) -
        ((int32_t)dig_T1 << 1))) *
        ((int32_t)dig_T2)) >> 11;

    var2 =
        (((((rawTemp >> 4) -
        ((int32_t)dig_T1)) *
        ((rawTemp >> 4) -
        ((int32_t)dig_T1))) >> 12) *
        ((int32_t)dig_T3)) >> 14;

    t_fine = var1 + var2;

    float T = (t_fine * 5 + 128) >> 8;

    return T / 100.0f;
}

float BME280::readHumidity()
{
    int32_t rawTemp;
    int32_t rawPress;
    int32_t rawHum;

    readRawData(&rawTemp, &rawPress, &rawHum);

    readTemperature();

    float h =
        (((float)t_fine) - 76800.0f);

    h = (rawHum -
        (((float)dig_H4) * 64.0f +
        (((float)dig_H5) / 16384.0f) * h))
        * (((float)dig_H2) / 65536.0f *
        (1.0f + (((float)dig_H6) / 67108864.0f) * h *
        (1.0f + (((float)dig_H3) / 67108864.0f) * h)));

    h = h * (1.0f -
        ((float)dig_H1) * h / 524288.0f);

    if(h > 100.0f)
        h = 100.0f;

    if(h < 0.0f)
        h = 0.0f;

    return h;
}

/* =========================================================
   PRESSURE
   ========================================================= */

float BME280::readPressure()
{
    int32_t rawTemp;
    int32_t rawPress;
    int32_t rawHum;

    readRawData(&rawTemp, &rawPress, &rawHum);

    readTemperature();

    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;

    var2 = var1 * var1 * (int64_t)dig_P6;
    var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);
    var2 = var2 + (((int64_t)dig_P4) << 35);

    var1 =
        ((var1 * var1 * (int64_t)dig_P3) >> 8) +
        ((var1 * (int64_t)dig_P2) << 12);

    var1 =
        (((((int64_t)1) << 47) + var1)) *
        ((int64_t)dig_P1) >> 33;

    if(var1 == 0)
    {
        return 0;
    }

    p = 1048576 - rawPress;

    p = (((p << 31) - var2) * 3125) / var1;

    var1 =
        (((int64_t)dig_P9) *
        (p >> 13) * (p >> 13)) >> 25;

    var2 =
        (((int64_t)dig_P8) * p) >> 19;

    p =
        ((p + var1 + var2) >> 8) +
        (((int64_t)dig_P7) << 4);

    return (float)p / 25600.0f;
}