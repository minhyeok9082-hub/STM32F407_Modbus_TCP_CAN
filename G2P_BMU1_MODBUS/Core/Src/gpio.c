/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */
char valve[14] = {0,0,};
/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, SPI_MODBUS_CE_Pin|LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MODBUS_RESET_GPIO_Port, MODBUS_RESET_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, RELAY_P_Pin|RELAY_N_Pin|RELAY_Pre_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SPI_BMS_CE_GPIO_Port, SPI_BMS_CE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin : MODBUS_RESET_Pin */
  GPIO_InitStruct.Pin = MODBUS_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(MODBUS_RESET_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : SW_CON_Pin */
  GPIO_InitStruct.Pin = SW_CON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(SW_CON_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : SPI_MODBUS_CE_Pin LED_Pin */
  GPIO_InitStruct.Pin = SPI_MODBUS_CE_Pin|LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : RELAY_P_Pin RELAY_N_Pin RELAY_Pre_Pin */
  GPIO_InitStruct.Pin = RELAY_P_Pin|RELAY_N_Pin|RELAY_Pre_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : SPI_BMS_CE_Pin */
  GPIO_InitStruct.Pin = SPI_BMS_CE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(SPI_BMS_CE_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PD11 PD12 PD13 PD14
                           PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : DIP1_Pin DIP2_Pin */
  GPIO_InitStruct.Pin = DIP1_Pin|DIP2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */

void initial_GPIO(void)
{
	Relay_Positive_On();
	Relay_Nagative_On();
	Relay_Pre_On();
//	Valve_1_Off();
//	Valve_2_Off();
//	Valve_3_Off();
//	Valve_4_Off();
//	Valve_5_Off();
//	Valve_6_Off();
//	Valve_7_Off();
//	Valve_8_Off();
//	Valve_9_Off();
//	Valve_10_Off();
//	Valve_11_Off();
//	Valve_12_Off();
//	Valve_13_Off();
//	Valve_14_Off();
}
void Relay_Positive_On(void)
{
	HAL_GPIO_WritePin(RELAY_P_GPIO_Port, RELAY_P_Pin, SET);
}
void Relay_Positive_Off(void)
{
	HAL_GPIO_WritePin(RELAY_P_GPIO_Port, RELAY_P_Pin, RESET);
}
void Relay_Nagative_On(void)
{
	HAL_GPIO_WritePin(RELAY_N_GPIO_Port, RELAY_N_Pin, SET);
}
void Relay_Nagative_Off(void)
{
	HAL_GPIO_WritePin(RELAY_N_GPIO_Port, RELAY_N_Pin, RESET);
}
void Relay_Pre_On(void)
{
	HAL_GPIO_WritePin(RELAY_Pre_GPIO_Port, RELAY_Pre_Pin, SET);
}
void Relay_Pre_Off(void)
{
	HAL_GPIO_WritePin(RELAY_Pre_GPIO_Port, RELAY_Pre_Pin, RESET);
}

//void Valve_1_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_1_GPIO_Port, VALVE_1_Pin, SET);
//}
//void Valve_1_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_1_GPIO_Port, VALVE_1_Pin, RESET);
//}
//void Valve_2_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_2_GPIO_Port, VALVE_2_Pin, SET);
//}
//void Valve_2_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_2_GPIO_Port, VALVE_2_Pin, RESET);
//}
//void Valve_3_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_3_GPIO_Port, VALVE_3_Pin, SET);
//}
//void Valve_3_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_3_GPIO_Port, VALVE_3_Pin, RESET);
//}
//void Valve_4_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_4_GPIO_Port, VALVE_4_Pin, SET);
//}
//void Valve_4_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_4_GPIO_Port, VALVE_4_Pin, RESET);
//}
//void Valve_5_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_5_GPIO_Port, VALVE_5_Pin, SET);
//}
//void Valve_5_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_5_GPIO_Port, VALVE_5_Pin, RESET);
//}
//void Valve_6_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_6_GPIO_Port, VALVE_6_Pin, SET);
//}
//void Valve_6_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_6_GPIO_Port, VALVE_6_Pin, RESET);
//}
//void Valve_7_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_7_GPIO_Port, VALVE_7_Pin, SET);
//}
//void Valve_7_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_7_GPIO_Port, VALVE_7_Pin, RESET);
//}
//void Valve_8_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_8_GPIO_Port, VALVE_8_Pin, SET);
//}
//void Valve_8_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_8_GPIO_Port, VALVE_8_Pin, RESET);
//}
//void Valve_9_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_9_GPIO_Port, VALVE_9_Pin, SET);
//}
//void Valve_9_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_9_GPIO_Port, VALVE_9_Pin, RESET);
//}
//void Valve_10_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_10_GPIO_Port, VALVE_10_Pin, SET);
//}
//void Valve_10_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_10_GPIO_Port, VALVE_10_Pin, RESET);
//}
//void Valve_11_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_11_GPIO_Port, VALVE_11_Pin, SET);
//}
//void Valve_11_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_11_GPIO_Port, VALVE_11_Pin, RESET);
//}
//void Valve_12_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_12_GPIO_Port, VALVE_12_Pin, SET);
//}
//void Valve_12_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_12_GPIO_Port, VALVE_12_Pin, RESET);
//}
//void Valve_13_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_13_GPIO_Port, VALVE_13_Pin, SET);
//}
//void Valve_13_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_13_GPIO_Port, VALVE_13_Pin, RESET);
//}
//void Valve_14_On(void)
//{
//	HAL_GPIO_WritePin(VALVE_14_GPIO_Port, VALVE_14_Pin, SET);
//}
//void Valve_14_Off(void)
//{
//	HAL_GPIO_WritePin(VALVE_14_GPIO_Port, VALVE_14_Pin, RESET);
//}
//void Check_valve_1(void)
//{
//	valve[0] = HAL_GPIO_ReadPin(VALVE_S1_GPIO_Port,VALVE_S1_Pin);
//}
//void Check_valve_2(void)
//{
//	valve[1] = HAL_GPIO_ReadPin(VALVE_S2_GPIO_Port,VALVE_S2_Pin);
//}
//void Check_valve_3(void)
//{
//	valve[2] = HAL_GPIO_ReadPin(VALVE_S3_GPIO_Port,VALVE_S3_Pin);
//}
//void Check_valve_4(void)
//{
//	valve[3] = HAL_GPIO_ReadPin(VALVE_S4_GPIO_Port,VALVE_S4_Pin);
//}
//void Check_valve_5(void)
//{
//	valve[4] = HAL_GPIO_ReadPin(VALVE_S5_GPIO_Port,VALVE_S5_Pin);
//}
//void Check_valve_6(void)
//{
//	valve[5] = HAL_GPIO_ReadPin(VALVE_S6_GPIO_Port,VALVE_S6_Pin);
//}
//void Check_valve_7(void)
//{
//	valve[6] = HAL_GPIO_ReadPin(VALVE_S7_GPIO_Port,VALVE_S7_Pin);
//}
//void Check_valve_8(void)
//{
//	valve[7] = HAL_GPIO_ReadPin(VALVE_S8_GPIO_Port,VALVE_S8_Pin);
//}
//void Check_valve_9(void)
//{
//	valve[8] = HAL_GPIO_ReadPin(VALVE_S9_GPIO_Port,VALVE_S9_Pin);
//}
//void Check_valve_10(void)
//{
//	valve[9] = HAL_GPIO_ReadPin(VALVE_S10_GPIO_Port,VALVE_S10_Pin);
//}
//void Check_valve_11(void)
//{
//	valve[10] = HAL_GPIO_ReadPin(VALVE_S11_GPIO_Port,VALVE_S11_Pin);
//}
//void Check_valve_12(void)
//{
//	valve[11] = HAL_GPIO_ReadPin(VALVE_S12_GPIO_Port,VALVE_S12_Pin);
//}
//void Check_valve_13(void)
//{
//	valve[12] = HAL_GPIO_ReadPin(VALVE_S13_GPIO_Port,VALVE_S13_Pin);
//}
//void Check_valve_14(void)
//{
//	valve[13] = HAL_GPIO_ReadPin(VALVE_S14_GPIO_Port,VALVE_S14_Pin);
//}
char SW_CON = 0;
void Check_SW_CON(void)
{
	SW_CON = HAL_GPIO_ReadPin(SW_CON_GPIO_Port,SW_CON_Pin);
}

/* USER CODE END 2 */
