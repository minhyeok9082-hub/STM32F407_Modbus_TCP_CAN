/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdint.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void CAN_RX_init(void);
extern SPI_HandleTypeDef hspi2;
extern CAN_HandleTypeDef hcan2;
extern uint8_t fault_code;
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SW_CON_Pin GPIO_PIN_4
#define SW_CON_GPIO_Port GPIOE
#define MCKL_IN_Pin GPIO_PIN_0
#define MCKL_IN_GPIO_Port GPIOH
#define MCKL_OUT_Pin GPIO_PIN_1
#define MCKL_OUT_GPIO_Port GPIOH
#define SPI_BMS_MISO_Pin GPIO_PIN_2
#define SPI_BMS_MISO_GPIO_Port GPIOC
#define SPI_BMS_MOSI_Pin GPIO_PIN_3
#define SPI_BMS_MOSI_GPIO_Port GPIOC
#define SPI_MODBUS_SCK_Pin GPIO_PIN_5
#define SPI_MODBUS_SCK_GPIO_Port GPIOA
#define SPI_MODBUS_MISO_Pin GPIO_PIN_6
#define SPI_MODBUS_MISO_GPIO_Port GPIOA
#define SPI_MODBUS_MOSI_Pin GPIO_PIN_7
#define SPI_MODBUS_MOSI_GPIO_Port GPIOA
#define MODBUS_RESET_Pin GPIO_PIN_4
#define MODBUS_RESET_GPIO_Port GPIOA
#define SPI_MODBUS_CE_Pin GPIO_PIN_4
#define SPI_MODBUS_CE_GPIO_Port GPIOC
#define CURRENT_SENSE_HI_Pin GPIO_PIN_5
#define CURRENT_SENSE_HI_GPIO_Port GPIOC
#define MODULE_VOLT_SENSE_Pin GPIO_PIN_0
#define MODULE_VOLT_SENSE_GPIO_Port GPIOB
#define CURRENT_SENSE_LO_Pin GPIO_PIN_1
#define CURRENT_SENSE_LO_GPIO_Port GPIOB
#define RELAY_P_Pin GPIO_PIN_7
#define RELAY_P_GPIO_Port GPIOE
#define RELAY_N_Pin GPIO_PIN_8
#define RELAY_N_GPIO_Port GPIOE
#define RELAY_Pre_Pin GPIO_PIN_9
#define RELAY_Pre_GPIO_Port GPIOE
#define SPI_BMS_SCK_Pin GPIO_PIN_10
#define SPI_BMS_SCK_GPIO_Port GPIOB
#define SPI_BMS_CE_Pin GPIO_PIN_12
#define SPI_BMS_CE_GPIO_Port GPIOB
#define LED_Pin GPIO_PIN_7
#define LED_GPIO_Port GPIOC
#define SWD_DIO_Pin GPIO_PIN_13
#define SWD_DIO_GPIO_Port GPIOA
#define SWD_CLK_Pin GPIO_PIN_14
#define SWD_CLK_GPIO_Port GPIOA
#define UART_DEBUG_TX_Pin GPIO_PIN_10
#define UART_DEBUG_TX_GPIO_Port GPIOC
#define UART_DEBUG_RX_Pin GPIO_PIN_11
#define UART_DEBUG_RX_GPIO_Port GPIOC
#define CAN2_RX_Pin GPIO_PIN_5
#define CAN2_RX_GPIO_Port GPIOB
#define CAN2_TX_Pin GPIO_PIN_6
#define CAN2_TX_GPIO_Port GPIOB
#define DIP1_Pin GPIO_PIN_0
#define DIP1_GPIO_Port GPIOE
#define DIP2_Pin GPIO_PIN_1
#define DIP2_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */
#define D_UART_PRINTF // printf to UART channel
#define D_UART_DMA
#define D_INPUT_DEBUG
#define D_CHECK_BLANCING

#define TRUE		1
#define FALSE		0
#define ON			1
#define OFF			0
#define READY		1
#define NOT_READY	0

#define C_UART_DEBUG_CH				huart4
#define C_UART_DEBUG_INSTANCE		UART4

//#define D_CHECK_BLANCING
#define D_CAN_DEBUG
//#define D_USE_ADC2TEMP_TBL

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
