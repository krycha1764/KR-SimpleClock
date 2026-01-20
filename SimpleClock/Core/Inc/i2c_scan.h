/*
 * i2c_scan.h
 *
 *  Created on: 19 sty 2026
 *      Author: mikolaj
 */

#ifndef INC_I2C_SCAN_H_
#define INC_I2C_SCAN_H_

#include "main.h"
#include <stdio.h>

void i2c_scan(I2C_HandleTypeDef* hi2c, UART_HandleTypeDef* huart);


#endif /* INC_I2C_SCAN_H_ */
