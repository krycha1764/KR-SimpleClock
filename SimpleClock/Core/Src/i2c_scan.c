/*
 * i2c_scan.c
 *
 *  Created on: 19 sty 2026
 *      Author: mikolaj
 */

#include "i2c_scan.h"

void i2c_scan(I2C_HandleTypeDef* hi2c, UART_HandleTypeDef* huart) {
	char text[64];
	for (uint16_t i = 0; i < 256; i++) {
		int res = HAL_I2C_IsDeviceReady(hi2c, i, 5, 100);
		if (res == 0) {
			int size = sprintf(text, "device found: %X\n", i);
			HAL_UART_Transmit(huart, (uint8_t*) text, size, 100);
		} else {
			int size = sprintf(text, "device NOT found: %X\n", i);
			HAL_UART_Transmit(huart, (uint8_t*) text, size, 100);
		}
	}
}
