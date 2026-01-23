/*
 * utils.h
 *
 *  Created on: 19 sty 2026
 *      Author: mikolaj
 */

#ifndef INC_UTILS_H_
#define INC_UTILS_H_

#include "main.h"
#include <stdio.h>
#include "LCD_HD44780.h"
#include "DS3231.h"

void printTime(struct DS3231_time* ptime);
void printSetTime(struct DS3231_time* ptime);
void printAlarmTime(struct DS3231_time* ptime);
void setTime(int8_t pos, struct DS3231_time* stime);
void setTimeAlarm(int8_t pos, struct DS3231_time* stime);
uint8_t readButtons(void);
void printSetCursor(int8_t pos);
void printAlarmCursor(int8_t pos);

#endif /* INC_UTILS_H_ */
