/*
 * DS3231.c
 *
 *  Created on: 6 sty 2026
 *      Author: mikolaj
 */

#include "DS3231.h"

uint8_t bcd2dec(uint8_t bcd) { // convert from bcd
	return (((bcd & 0xF0)>>4) *10) + (bcd & 0x0F);
}

uint8_t dec2bcd(uint8_t dec) { // convert to bcd
	return ((dec / 10)<<4) | (dec % 10);
}

void DS3231_Init(I2C_HandleTypeDef *hi2c, uint8_t devAdress) { // initialization
	DS3231_WriteRegister(hi2c, devAdress, DS3231_reg_control, 0b00000100);
	DS3231_WriteRegister(hi2c, devAdress, DS3231_reg_status, 0b00000000);
	while( (DS3231_ReadRegister(hi2c, devAdress, DS3231_reg_status) & (1<<2) ));
	DS3231_WriteRegister(hi2c, devAdress, DS3231_reg_control, 0b00100100);
}

void DS3231_WriteRegister(I2C_HandleTypeDef *hi2c, uint8_t devAdress, uint8_t regAdress, uint8_t val) {
	uint8_t data[2];
	data[0] = regAdress;
	data[1] = val;
	HAL_I2C_Master_Transmit(hi2c, devAdress, data, 2, DS3231_I2C_TIMEOUT);
}

uint8_t DS3231_ReadRegister(I2C_HandleTypeDef *hi2c, uint8_t devAdress, uint8_t regAdress) {
	uint8_t data;
	HAL_I2C_Master_Transmit(hi2c, devAdress, &data, 1, DS3231_I2C_TIMEOUT);
	HAL_I2C_Master_Receive(hi2c, devAdress, &data, 1, DS3231_I2C_TIMEOUT);
	return data;
}

void DS3231_ReadTime(I2C_HandleTypeDef *hi2c, uint8_t devAdress, struct DS3231_time* time) {
	uint8_t rtc_buff[7];
	HAL_I2C_Mem_Read(hi2c, devAdress, DS3231_reg_seconds, 1, rtc_buff, 7, DS3231_I2C_TIMEOUT); // read all time registers
	time->tm_sec = bcd2dec(rtc_buff[0]);
	time->tm_min = bcd2dec(rtc_buff[1]);
	time->tm_hour = bcd2dec(rtc_buff[2] & 0x3F);
	time->tm_wday = bcd2dec(rtc_buff[3]);
	time->tm_mday = bcd2dec(rtc_buff[4]);
	time->tm_mon = bcd2dec(rtc_buff[5] & 0x1F);
	time->tm_year = 2000 + bcd2dec(rtc_buff[6]);
}

void DS3231_WriteTime(I2C_HandleTypeDef *hi2c, uint8_t devAdress, struct DS3231_time* time) {
	uint8_t rtc_buff[7];
	rtc_buff[0] = dec2bcd(time->tm_sec);
	rtc_buff[1] = dec2bcd(time->tm_min);
	rtc_buff[2] = dec2bcd(time->tm_hour);
	rtc_buff[3] = dec2bcd(time->tm_wday);
	rtc_buff[4] = dec2bcd(time->tm_mday);
	rtc_buff[5] = dec2bcd(time->tm_mon);
	rtc_buff[6] = dec2bcd(time->tm_year - 2000);
	HAL_I2C_Mem_Write(hi2c, devAdress, DS3231_reg_seconds, 1, rtc_buff, 7, DS3231_I2C_TIMEOUT); // write all time registers
}

void DS3231_fixRTC(void) { // fixing I2C desync

	GPIO_InitTypeDef GPIO_InitStruct = {0};

	GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	for(uint8_t i = 0; i < 20; i++) {
		HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_8); // toggling GPIO couple of times
		HAL_Delay(1);
	}
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, 1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, 1);

	GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
