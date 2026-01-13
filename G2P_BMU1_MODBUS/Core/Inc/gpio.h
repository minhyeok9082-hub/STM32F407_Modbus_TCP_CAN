/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
extern char valve[14];
/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */
void initial_GPIO(void);
void Relay_Positive_On(void);
void Relay_Positive_Off(void);
void Relay_Nagative_On(void);
void Relay_Nagative_Off(void);
void Relay_Pre_On(void);
void Relay_Pre_Off(void);
void Valve_1_On(void);
void Valve_1_Off(void);
void Valve_2_On(void);
void Valve_2_Off(void);
void Valve_3_On(void);
void Valve_3_Off(void);
void Valve_4_On(void);
void Valve_4_Off(void);
void Valve_5_On(void);
void Valve_5_Off(void);
void Valve_6_On(void);
void Valve_6_Off(void);
void Valve_7_On(void);
void Valve_7_Off(void);
void Valve_8_On(void);
void Valve_8_Off(void);
void Valve_9_On(void);
void Valve_9_Off(void);
void Valve_10_On(void);
void Valve_10_Off(void);
void Valve_11_On(void);
void Valve_11_Off(void);
void Valve_12_On(void);
void Valve_12_Off(void);
void Valve_13_On(void);
void Valve_13_Off(void);
void Valve_14_On(void);
void Valve_14_Off(void);
void Check_valve_1(void);
void Check_valve_2(void);
void Check_valve_3(void);
void Check_valve_4(void);
void Check_valve_5(void);
void Check_valve_6(void);
void Check_valve_7(void);
void Check_valve_8(void);
void Check_valve_9(void);
void Check_valve_10(void);
void Check_valve_11(void);
void Check_valve_12(void);
void Check_valve_13(void);
void Check_valve_14(void);
void Check_SW_CON(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

