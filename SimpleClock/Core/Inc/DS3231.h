/*
 * DS3231.h
 *
 *  Created on: 6 sty 2026
 *      Author: mikolaj
 */

#ifndef INC_DS3231_H_
#define INC_DS3231_H_

#include "main.h"
#include <time.h>

struct DS3231_time {
	int tm_year;
	int tm_mon;
	int tm_mday;
	int tm_hour;
	int tm_min;
	int tm_sec;
	int tm_wday;
};

enum DS3231_Registers {
	DS3231_reg_seconds,
	DS3231_reg_minutes,
	DS3231_reg_hours,
	DS3231_reg_wday,
	DS3231_reg_date,
	DS3231_reg_month,
	DS3231_reg_year,
	DS3231_reg_a1_seconds,
	DS3231_reg_a1_minutes,
	DS3231_reg_a1_hours,
	DS3231_reg_a1_date,
	DS3231_reg_a2_minutes,
	DS3231_reg_a2_hours,
	DS3231_reg_a2_date,
	DS3231_reg_control,
	DS3231_reg_status,
	DS3231_reg_aging,
	DS3231_reg_temph,
	DS3231_reg_templ
};

#define DS3231_I2C_TIMEOUT 10

void DS3231_Init(I2C_HandleTypeDef *hi2c, uint8_t devAdress);

void DS3231_WriteRegister(I2C_HandleTypeDef *hi2c, uint8_t devAdress, uint8_t regAdress, uint8_t val);
uint8_t DS3231_ReadRegister(I2C_HandleTypeDef *hi2c, uint8_t devAdress, uint8_t regAdress);

void DS3231_ReadTime(I2C_HandleTypeDef *hi2c, uint8_t devAdress, struct DS3231_time* time);
void DS3231_WriteTime(I2C_HandleTypeDef *hi2c, uint8_t devAdress, struct DS3231_time* time);

void DS3231_fixRTC(void);

#endif /* INC_DS3231_H_ */
