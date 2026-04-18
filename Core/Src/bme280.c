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
	HAL_I2C_Mem_Read(&hi2c1, 0X76<<1, 0XF2, 1, &data, 1, 100);

	data = 0X27;
	HAL_I2C_Mem_Read(&hi2c1, 0X76<<1, 0XF4, 1, &data, 1, 100);

	data = 0X00;
	HAL_I2C_Mem_Read(&hi2c1, 0X76<<1, 0XF5, 1, &data, 1, 100);

}
