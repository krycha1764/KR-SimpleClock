/*
 * utils.c
 *
 *  Created on: 19 sty 2026
 *      Author: mikolaj
 */

#include "utils.h"

void printTime(struct DS3231_time* ptime) { // print LCD in time mode
	size_t size = 0;
	char text[32];
	UNUSED(size);
	LCD_Cls();
	LCD_Locate(0, 0);
	size = sprintf(text, "%02d:%02d:%02d", ptime->tm_hour, ptime->tm_min,
			ptime->tm_sec);
	LCD_String(text);
	LCD_Locate(0, 1);
	size = sprintf(text, "%02d-%02d-%04d", ptime->tm_mday, ptime->tm_mon,
			ptime->tm_year);
	LCD_String(text);
}

void printSetTime(struct DS3231_time* ptime) { // print LCD in set mode
	size_t size = 0;
	char text[32];
	UNUSED(size);
	LCD_Cls();
	LCD_Locate(0, 0);
	size = sprintf(text, "%02d:%02d SET", ptime->tm_hour, ptime->tm_min);
	LCD_String(text);
	LCD_Locate(0, 1);
	size = sprintf(text, "%02d-%02d-%04d", ptime->tm_mday, ptime->tm_mon,
			ptime->tm_year);
	LCD_String(text);
}

void printAlarmTime(struct DS3231_time* ptime) { // print LCD in alarm mode
	size_t size = 0;
	char text[32];
	UNUSED(size);
	LCD_Cls();
	LCD_Locate(0, 0);
	size = sprintf(text, "%02d:%02d", ptime->tm_hour, ptime->tm_min);
	LCD_String(text);
	LCD_Locate(0, 1);
	size = sprintf(text, "ALARM");
	LCD_String(text);
}

void setTime(int8_t pos, struct DS3231_time* stime) { // change time based on position
	switch (pos) {
	case 0:
		stime->tm_year++;
		if(stime->tm_year > 2050) stime->tm_year = 2000;
		break;
	case 1:
		stime->tm_mon++;
		if(stime->tm_mon > 12) stime->tm_mon = 1;
		break;
	case 2:
		stime->tm_mday++;
		if(stime->tm_mday > 31) stime->tm_mday = 1;
		break;
	case 3:
		stime->tm_min++;
		if(stime->tm_min > 59) stime->tm_min= 0;
		break;
	case 4:
		stime->tm_hour++;
		if(stime->tm_hour > 23) stime->tm_hour = 0;
		break;
	default:
		break;
	}
}

void setTimeAlarm(int8_t pos, struct DS3231_time* stime) { // change time based on position
	switch (pos) {
	case 0:
		stime->tm_min++;
		if(stime->tm_min > 59) stime->tm_min= 0;
		break;
	case 1:
		stime->tm_hour++;
		if(stime->tm_hour > 23) stime->tm_hour = 0;
		break;
	default:
		break;
	}
}

uint8_t readButtons(void) { // read  input buttons
	uint8_t tmp = 0;
	if(!HAL_GPIO_ReadPin(S1_GPIO_Port, S1_Pin)) tmp |= 0b00000001;
	if(!HAL_GPIO_ReadPin(S2_GPIO_Port, S2_Pin)) tmp |= 0b00000010;
	if(!HAL_GPIO_ReadPin(S3_GPIO_Port, S3_Pin)) tmp |= 0b00000100;
	if(!HAL_GPIO_ReadPin(S4_GPIO_Port, S4_Pin)) tmp |= 0b00001000;
	if(!HAL_GPIO_ReadPin(B_BUTTON_GPIO_Port, B_BUTTON_Pin)) tmp |= 0b00010000;
	return tmp;
}

void printSetCursor(int8_t pos) { // show LCD cursor
	LCD_Cursor(1);
	switch(pos) {
	case 0:
		LCD_Locate(9, 1);
		break;
	case 1:
		LCD_Locate(4, 1);
		break;
	case 2:
		LCD_Locate(1, 1);
		break;
	case 3:
		LCD_Locate(4, 0);
		break;
	case 4:
		LCD_Locate(1, 0);
		break;
	default:
		break;
	}
}

void printAlarmCursor(int8_t pos) { // show LCD cursor
	LCD_Cursor(1);
	switch(pos) {
	case 0:
		LCD_Locate(4, 0);
		break;
	case 1:
		LCD_Locate(1, 0);
		break;
	default:
		break;
	}
}
