/*
 * bme280.c
 *
 *  Created on: 18-Apr-2026
 *      Author: sumed
 */

#include "bme280.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;

void BME280_ReadChipID(void)
{
	char msg[50];
	uint8_t chip_id;

	HAL_I2C_Mem_Read(&hi2c1, 0X76<<1, 0XD0, 1, &chip_id, 1, 100);

	sprintf(msg, "Chip Id: 0X%02X\r\n", chip_id);
	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
}

void BME280_Init(void)
{
	uint8_t data;

	data = 0X01;
	HAL_I2C_Mem_Write(&hi2c1, 0X76<<1, 0XF2, 1, &data, 1, 100);

	data = 0X27;
	HAL_I2C_Mem_Write(&hi2c1, 0X76<<1, 0XF4, 1, &data, 1, 100);

	data = 0X00;
	HAL_I2C_Mem_Write(&hi2c1, 0X76<<1, 0XF5, 1, &data, 1, 100);

}

void BME280_ReadRaw(void)
{
	uint8_t buf[8];
	uint32_t pressure_raw;
	uint32_t temperature_raw;
	uint32_t humidity_raw;
	char msg[100];

	HAL_I2C_Mem_Read(&hi2c1, 0X76<<1, 0XF7, 1, buf, 8, 100);

	pressure_raw = (buf[0]<<12) | (buf[1]<<4) | (buf[2]>>4);
	temperature_raw = (buf[3]<<12) | (buf[4]<<4) | (buf[5]>>4);
	humidity_raw = (buf[6]<<8) | buf[7];

	sprintf(msg, "Raw pressure data : %lu \r\n Raw temperature data : %lu \r\n Raw humidity data: %lu",
			pressure_raw,
			temperature_raw,
			humidity_raw);

	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
}



