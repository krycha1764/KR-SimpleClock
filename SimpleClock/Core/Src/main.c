/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "DS3231.h"
#include "LCD_HD44780.h"
#include "i2c_scan.h"
#include "utils.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DS3231_ADDR 0xD0 // RTC address

#define DEBOUNCE_TIMER 100 // in ms
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

// 0 - show time
// 1 - set time
// 2 - set alarm
uint8_t mode = 0; // mode of operation

extern I2C_HandleTypeDef hi2c1; // peripherals handlers
extern UART_HandleTypeDef huart2;

char text[100]; // text buffer

struct DS3231_time prev_time; // time structures
struct DS3231_time curr_time;
struct DS3231_time alarm_time;
volatile struct DS3231_time set_time;

volatile uint8_t readySet = 0; // UART variables
uint8_t recv_buff[128];

uint8_t debounceTime = 0; // buttons variables
uint8_t buttons = 0;
uint8_t pbuttons = 0;
uint8_t buttonsReady = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) { // UART callback
	if (huart->Instance == USART2) {
		if ((recv_buff[0] == 'S') && (!readySet)) {
			sscanf((char*) recv_buff, "S %02d:%02d:%02d %02d-%02d-%04d\n\r",
					&set_time.tm_hour, &set_time.tm_min, &set_time.tm_sec,
					&set_time.tm_mday, &set_time.tm_mon, &set_time.tm_year);
			readySet = 1;
		}
		HAL_UARTEx_ReceiveToIdle_DMA(&huart2, recv_buff, 128);
	}
}

void HAL_SYSTICK_Callback(void) { // SYSTICK 1ms
	if(debounceTime) debounceTime--;
}

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

	memset((void*) &prev_time, 0, sizeof(prev_time)); // reset variables
	memset((void*) &curr_time, 0, sizeof(curr_time));
	memset((void*) &alarm_time, 0, sizeof(alarm_time));
	memset((void*) &set_time, 0, sizeof(set_time));
	memset((void*) &text, 0, sizeof(text));
	memset((void*) &recv_buff, 0, sizeof(recv_buff));

	HAL_UARTEx_ReceiveToIdle_DMA(&huart2, recv_buff, 128); // UART DMA listen

	LCD_Init(); // LCD init

	DS3231_fixRTC(); // fix RTC desync

	//i2c_scan(&hi2c1, &huart2);

	if (HAL_I2C_IsDeviceReady(&hi2c1, DS3231_ADDR, 5, 100)) { // check if RTC is ready
		size_t size = sprintf(text, "Cannot find DS3231 :(\n");
		HAL_UART_Transmit(&huart2, (uint8_t*) text, size, 100);
		size = sprintf(text, "Can't find RTC");
		LCD_Cls();
		LCD_Locate(0, 0);
		LCD_String(text);
		HAL_Delay(500);
		NVIC_SystemReset();
	}

	DS3231_Init(&hi2c1, DS3231_ADDR); // RTC init

	int8_t mod_pos = 0; // cursor position to set time

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {

		uint8_t timeChaged = 0; // is time changed
		size_t size = 0;

		if (readySet) { // write time to RTC
			DS3231_WriteTime(&hi2c1, DS3231_ADDR,
					(struct DS3231_time*) &set_time);
			readySet = 0;
		}

		DS3231_ReadTime(&hi2c1, DS3231_ADDR, &curr_time); // read time from RTC

		if (memcmp(&curr_time, &prev_time, sizeof(curr_time)) != 0) { // check if next second arrived
			timeChaged = 1;
			memcpy(&prev_time, &curr_time, sizeof(curr_time));
		}

		if(timeChaged) {
			size = sprintf(text, "%02d:%02d:%02d %02d-%02d-%04d\n", // print time to UART
					curr_time.tm_hour, curr_time.tm_min, curr_time.tm_sec,
					curr_time.tm_mday, curr_time.tm_mon, curr_time.tm_year);
			HAL_UART_Transmit(&huart2, (uint8_t*) text, size, 100);

			if ((alarm_time.tm_hour == curr_time.tm_hour) // alarm check
					& (alarm_time.tm_min == curr_time.tm_min)
					& (alarm_time.tm_sec == curr_time.tm_sec)) {
				HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, 1);
			}
		}

		if((debounceTime == 0) && (buttonsReady == 0)) {
			buttons = readButtons(); // read buttons
		}
		if(buttons != pbuttons) {
			debounceTime = DEBOUNCE_TIMER; // set debounce time
			pbuttons = buttons;
			buttonsReady = 1; // mark buttons ready to be processed
		}
		if(buttons == 0) buttonsReady = 0; // fix for releasing button

		if(buttonsReady) {
			if(buttons & 0b00000001) { // S1 change mode
				mode++;
				if(mode > 2) mode = 0;
				buttonsReady = 0;
				memcpy((struct DS3231_time*)&set_time, &curr_time, sizeof(curr_time));
				mod_pos = 0;
			}
			if(buttons & 0b00010000) { // B_BUTTON reset alarm
				HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, 0);
				buttonsReady = 0;
			}
		}

		switch (mode) {
		case 0: // show time mode
			if(buttonsReady) buttonsReady = 0; // dummy process buttons
			if(!timeChaged) break;
			LCD_Cursor(0);
			printTime(&curr_time);
			break;
		case 1: // set time mode
			if(buttonsReady) {
				if(buttons & 0b00000010) { // left
					mod_pos++;
					if(mod_pos > 4) mod_pos = 4;
					buttonsReady = 0;
				}
				if(buttons & 0b00000100) { // right
					mod_pos--;
					if(mod_pos < 0) mod_pos = 0;
					buttonsReady = 0;
				}
				if(buttons & 0b00001000) { // change val
					setTime(mod_pos, (struct DS3231_time*)&set_time);
					readySet = 1;
					buttonsReady = 0;
				}
			}
			if(timeChaged) {
				printSetTime((struct DS3231_time*)&set_time);
				printSetCursor(mod_pos);
			}
			break;
		case 2: // set alarm mode
			if (buttonsReady) {
				if (buttons & 0b00000010) { // left
					mod_pos++;
					if (mod_pos > 1) mod_pos = 1;
					buttonsReady = 0;
				}
				if (buttons & 0b00000100) { // right
					mod_pos--;
					if (mod_pos < 0) mod_pos = 0;
					buttonsReady = 0;
				}
				if (buttons & 0b00001000) { // change val
					setTimeAlarm(mod_pos, (struct DS3231_time*) &alarm_time);
					buttonsReady = 0;
				}
			}
			if(timeChaged) {
				printAlarmTime((struct DS3231_time*) &alarm_time);
				printAlarmCursor(mod_pos);
			}
			break;
		default: // wrong mode, shouldn't be possible
			size = sprintf(text, "ERROR :(");
			LCD_Cls();
			LCD_Locate(0, 0);
			LCD_String(text);
			break;
		}

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
	}
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
