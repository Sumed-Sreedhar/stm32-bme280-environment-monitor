/*
 * bme280.c
 */

#include "bme280.h"
#include <stdio.h>
#include <string.h>

static uint16_t dig_T1;
static int16_t  dig_T2;
static int16_t  dig_T3;
static uint16_t dig_P1;
static int16_t  dig_P2;
static int16_t  dig_P3;
static int16_t  dig_P4;
static int16_t  dig_P5;
static int16_t  dig_P6;
static int16_t  dig_P7;
static int16_t  dig_P8;
static int16_t  dig_P9;
static uint8_t  dig_H1;
static int16_t  dig_H2;
static uint8_t  dig_H3;
static int16_t  dig_H4;
static int16_t  dig_H5;
static int8_t   dig_H6;

static int32_t  t_fine;

extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;

#define BME280_ADDR   (0x76 << 1)

void BME280_ReadChipID(void)
{
    uint8_t chip_id;
    char msg[50];

    HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, 0xD0, 1, &chip_id, 1, 100);

    sprintf(msg, "\r\nChip ID: 0x%02X\r\n", chip_id);
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
}

void BME280_Init(void)
{
    uint8_t data;

    data = 0x01;
    HAL_I2C_Mem_Write(&hi2c1, BME280_ADDR, 0xF2, 1, &data, 1, 100);

    data = 0x27;
    HAL_I2C_Mem_Write(&hi2c1, BME280_ADDR, 0xF4, 1, &data, 1, 100);

    data = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, BME280_ADDR, 0xF5, 1, &data, 1, 100);
}

void BME280_LoadCalibration(void)
{
    uint8_t buf1[24];
    uint8_t buf2[7];

    HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, 0x88, 1, buf1, 24, 100);
    HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, 0xA1, 1, buf2, 7, 100);

    dig_T1 = (buf1[1] << 8) | buf1[0];
    dig_T2 = (buf1[3] << 8) | buf1[2];
    dig_T3 = (buf1[5] << 8) | buf1[4];

    dig_P1 = (buf1[7] << 8) | buf1[6];
    dig_P2 = (buf1[9] << 8) | buf1[8];
    dig_P3 = (buf1[11] << 8) | buf1[10];
    dig_P4 = (buf1[13] << 8) | buf1[12];
    dig_P5 = (buf1[15] << 8) | buf1[14];
    dig_P6 = (buf1[17] << 8) | buf1[16];
    dig_P7 = (buf1[19] << 8) | buf1[18];
    dig_P8 = (buf1[21] << 8) | buf1[20];
    dig_P9 = (buf1[23] << 8) | buf1[22];

    dig_H1 = buf2[0];
    dig_H2 = (buf2[2] << 8) | buf2[1];
    dig_H3 = buf2[3];
    dig_H4 = (buf2[4] << 4) | (buf2[5] & 0x0F);
    dig_H5 = (buf2[6] << 4) | (buf2[5] >> 4);
    dig_H6 = (int8_t)buf2[6];
}

int32_t BME280_CompensateTemp(int32_t adc_T)
{
    int32_t var1, var2, T;

    var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1)) *
            ((int32_t)dig_T2)) >> 11);

    var2 = ((((((adc_T >> 4) - ((int32_t)dig_T1)) *
             ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) *
             ((int32_t)dig_T3)) >> 14);

    t_fine = var1 + var2;

    T = (t_fine * 5 + 128) >> 8;

    return T;
}

uint32_t BME280_CompensatePressure(int32_t adc_P)
{
	int64_t var1, var2, p;
	var1 = ((int64_t)t_fine) - 128000;
	var2 = var1 * var1 * (int64_t)dig_P6;
	var2 = var2 + ((var1*(int64_t)dig_P5)<<17);
	var2 = var2 + (((int64_t)dig_P4)<<35);
	var1 = ((var1 * var1 * (int64_t)dig_P3)>>8) + ((var1 * (int64_t)dig_P2)<<12);
	var1 = (((((int64_t)1)<<47)+var1))*((int64_t)dig_P1)>>33;
	if (var1 == 0)
	{
		return 0; // avoid exception caused by division by zero
	}
	p = 1048576-adc_P;
	p = (((p<<31)-var2)*3125)/var1;
	var1 = (((int64_t)dig_P9) * (p>>13) * (p>>13)) >> 25;
	var2 = (((int64_t)dig_P8) * p) >> 19;
	p = ((p + var1 + var2) >> 8) + (((int64_t)dig_P7)<<4);
	return (uint32_t)p;
}

uint32_t BME280_CompensateHumidity(int32_t adc_H)
{
    int32_t v_x1_u32r;

    v_x1_u32r = (t_fine - 76800);

    v_x1_u32r = (((((adc_H << 14) - (((int32_t)dig_H4) << 20) -
                   (((int32_t)dig_H5) * v_x1_u32r)) + 16384) >> 15) *
                 (((((((v_x1_u32r * ((int32_t)dig_H6)) >> 10) *
                 (((v_x1_u32r * ((int32_t)dig_H3)) >> 11) + 32768)) >> 10) +
                 2097152) * ((int32_t)dig_H2) + 8192) >> 14));

    v_x1_u32r = v_x1_u32r -
               (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) *
               ((int32_t)dig_H1)) >> 4);

    if (v_x1_u32r < 0) v_x1_u32r = 0;
    if (v_x1_u32r > 419430400) v_x1_u32r = 419430400;

    return (uint32_t)(v_x1_u32r >> 12);
}

void BME280_ReadRaw(void)
{
    uint8_t buf[8];
    uint32_t pressure_raw;
    uint32_t temperature_raw;
    uint32_t humidity_raw;
    int32_t temp_c;
    uint32_t pressure_pa;
    uint32_t humidity;
    static char msg[260];

    HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, 0xF7, 1, buf, 8, 100);

    pressure_raw    = (buf[0] << 12) | (buf[1] << 4) | (buf[2] >> 4);
    temperature_raw = (buf[3] << 12) | (buf[4] << 4) | (buf[5] >> 4);
    humidity_raw    = (buf[6] << 8)  | buf[7];

    temp_c      = BME280_CompensateTemp(temperature_raw);
    pressure_pa = BME280_CompensatePressure(pressure_raw) / 256;
    humidity    = BME280_CompensateHumidity(humidity_raw);

    sprintf(msg,
            "\r\nRaw Pressure    : %lu"
            "\r\nRaw Temperature : %lu"
            "\r\nRaw Humidity    : %lu"
            "\r\n"
            "\r\nTemperature     : %ld.%02ld C"
            "\r\nPressure        : %lu.%02lu hPa"
            "\r\nHumidity        : %lu.%02lu %%\r\n",
            pressure_raw,
            temperature_raw,
            humidity_raw,
            temp_c / 100,
            temp_c % 100,
            pressure_pa / 100,
            pressure_pa % 100,
            humidity / 1024,
            ((humidity % 1024) * 100) / 1024);

    HAL_UART_Transmit_IT(&huart2, (uint8_t*)msg, strlen(msg));
}
