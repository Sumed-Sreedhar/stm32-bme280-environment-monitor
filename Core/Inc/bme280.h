/*
 * bme280.h
 *
 *  Created on: 18-Apr-2026
 *      Author: sumed
 */

#ifndef INC_BME280_H_
#define INC_BME280_H_

#include "main.h"

void BME280_ReadChipID(void);
void BME280_Init(void);
void BME280_ReadRaw(void);
void BME280_LoadCalibration(void);
int32_t BME280_CompensateTemp(int32_t adc_T);
uint32_t BME280_CompensatePressure(int32_t adc_P);


#endif /* INC_BME280_H_ */
