/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.c
  * @brief   This file provides code for the configuration
  *          of the ADC instances.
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
#define ADC_C_

#include "main.h"
#include "math.h"
#include "task.h"
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "adc.h"

/* USER CODE BEGIN 0 */

/*	delay_time			*
*	0x7ff 		0.270ms	*
*	0x4ff		0.170ms	*/
#define delay_time  0x5ff
double temp_sum = 0.0;
double min_temp = 0.0;
double max_temp = 0.0;
double avg_temp = 0.0;
uint8_t temp_max_num = 0;
uint8_t temp_min_num = 0;

uint32_t adc_val2[3] = {0,0,0};
uint32_t adc_Lcurr_init_val = 0;
uint32_t adc_Hcurr_init_val = 0;
double adc_voltage_val = 0;
double adc_Hcurrent_init_val = 0;
double adc_Hcurrent_val_temp = 0;
double adc_Hcurrent_val = 0;
double adc_Lcurrent_init_val = 0;
double adc_Lcurrent_val_temp = 0;
double adc_Lcurrent_val = 0;
uint32_t multiplexer_setting_gpio[10] = {
		(C1_CTL1|C1_CTL2|C1_CTL3|C1_CTL4|C2_CTL1|C2_CTL2|C2_CTL3|C2_CTL4) << 16U, 		// X0
		(((C1_CTL2|C1_CTL3|C1_CTL4|C2_CTL2|C2_CTL3|C2_CTL4) << 16U)+(C1_CTL1|C2_CTL1)), 	// X1
		(((C1_CTL1|C1_CTL3|C1_CTL4|C2_CTL1|C2_CTL3|C2_CTL4) << 16U)+(C1_CTL2|C2_CTL2)), 	// X2
		(((C1_CTL3|C1_CTL4|C2_CTL3|C2_CTL4) << 16U)+(C1_CTL1|C1_CTL2|C2_CTL1|C2_CTL2)), 	// X3
		(((C1_CTL1|C1_CTL2|C1_CTL4|C2_CTL1|C2_CTL2|C2_CTL4) << 16U)+(C1_CTL3|C2_CTL3)), 	// X4
		(((C1_CTL2|C1_CTL4|C2_CTL2|C2_CTL4) << 16U)+(C1_CTL1|C1_CTL3|C2_CTL1|C2_CTL3)), 	// X5
		(((C1_CTL1|C1_CTL4|C2_CTL1|C2_CTL4) << 16U)+(C1_CTL2|C1_CTL3|C2_CTL2|C2_CTL3)), 	// X6
		(((C1_CTL4|C2_CTL4) << 16U)+(C1_CTL1|C1_CTL2|C1_CTL3|C2_CTL1|C2_CTL2|C2_CTL3)), 	// X7
		(((C1_CTL1|C1_CTL2|C1_CTL3|C2_CTL1|C2_CTL2|C2_CTL3) << 16U)+(C1_CTL4|C2_CTL4)), 	// X8
		(((C1_CTL2|C1_CTL3|C2_CTL2|C2_CTL3) << 16U)+(C1_CTL1|C1_CTL4|C2_CTL1|C2_CTL4))}; 	// X9
/* USER CODE END 0 */

ADC_HandleTypeDef hadc2;

/* ADC2 init function */
void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc2.Init.Resolution = ADC_RESOLUTION_12B;
  hadc2.Init.ScanConvMode = ENABLE;
  hadc2.Init.ContinuousConvMode = DISABLE;
  hadc2.Init.DiscontinuousConvMode = ENABLE;
  hadc2.Init.NbrOfDiscConversion = 1;
  hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 3;
  hadc2.Init.DMAContinuousRequests = DISABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_15CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = 2;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_15;
  sConfig.Rank = 3;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

}

void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(adcHandle->Instance==ADC2)
  {
  /* USER CODE BEGIN ADC2_MspInit 0 */

  /* USER CODE END ADC2_MspInit 0 */
    /* ADC2 clock enable */
    __HAL_RCC_ADC2_CLK_ENABLE();

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**ADC2 GPIO Configuration
    PC5     ------> ADC2_IN15
    PB0     ------> ADC2_IN8
    PB1     ------> ADC2_IN9
    */
    GPIO_InitStruct.Pin = CURRENT_SENSE_HI_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(CURRENT_SENSE_HI_GPIO_Port, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = MODULE_VOLT_SENSE_Pin|CURRENT_SENSE_LO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN ADC2_MspInit 1 */

  /* USER CODE END ADC2_MspInit 1 */
  }
}

void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle)
{

  if(adcHandle->Instance==ADC2)
  {
  /* USER CODE BEGIN ADC2_MspDeInit 0 */

  /* USER CODE END ADC2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_ADC2_CLK_DISABLE();

    /**ADC2 GPIO Configuration
    PC5     ------> ADC2_IN15
    PB0     ------> ADC2_IN8
    PB1     ------> ADC2_IN9
    */
    HAL_GPIO_DeInit(CURRENT_SENSE_HI_GPIO_Port, CURRENT_SENSE_HI_Pin);

    HAL_GPIO_DeInit(GPIOB, MODULE_VOLT_SENSE_Pin|CURRENT_SENSE_LO_Pin);

  /* USER CODE BEGIN ADC2_MspDeInit 1 */

  /* USER CODE END ADC2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
// 바이?���???? ?���???? ?��?��
int8_t binary_search(uint16_t adc_value, uint8_t array_size)
{
    int low = 0;
    int high = array_size - 1;

    if(adc_value > swADC2Temp[0][0])
    {
    	return swADC2Temp[0][1];
    }
    else if(adc_value < swADC2Temp[array_size-1][0])
    {
    	return swADC2Temp[array_size-1][1];
    }
    else
    {
		while (low <= high)
		{
			int mid = low + (high - low) / 2;
			// ADC값이 배열 ?��?�� 존재?��?�� 경우 ?��?�� ?��?��?��?�� ?��?�� 반환
			if (swADC2Temp[mid][0] == adc_value)
			{
				return swADC2Temp[mid][1];
			}
			// ADC값이 ?��?�� �?????��?��?�� 값보?�� ?�� 경우
			else if (swADC2Temp[mid][0] > adc_value)
			{
				low = mid + 1;
			}
			// ADC값이 ?��?�� �?????��?��?�� 값보?�� ?�� 경우
			else
			{
				high = mid - 1;
			}
		}
		// ADC값이 배열 ?��?�� 존재?���???? ?��?�� 경우
		// �?????�� �????까운 ?�� 값의 ?��균을 구하?�� 반환
		uint8_t closest_index = (low + high) / 2;
		return (swADC2Temp[closest_index][1] + swADC2Temp[closest_index + 1][1]) / 2;
    }
}

void ADC_Error_Handler(void)
{
	while(1)
	{
	}
}

//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* AdcHandle)
//{
//
//}


void Current_offset(void)
{
	HAL_ADC_Start(&hadc2);
	while(HAL_ADC_PollForConversion(&hadc2, 10) != HAL_OK);
	HAL_ADC_Start(&hadc2);
	while(HAL_ADC_PollForConversion(&hadc2, 10) != HAL_OK);
	adc_Lcurr_init_val= HAL_ADC_GetValue(&hadc2); //initial value for current calculation
	adc_Lcurrent_init_val = (double)adc_Lcurr_init_val/ADC_MAX_VALUE*REF_VOLTAGE;
	HAL_ADC_Start(&hadc2);
	while(HAL_ADC_PollForConversion(&hadc2, 10) != HAL_OK);
	adc_Hcurr_init_val= HAL_ADC_GetValue(&hadc2); //initial value for current calculation
	adc_Hcurrent_init_val = (double)adc_Hcurr_init_val/ADC_MAX_VALUE*REF_VOLTAGE;
	HAL_ADC_Stop(&hadc2);
#ifdef D_USE_ADC2TEMP_TBL
	array_size_ADC2Temp = sizeof(swADC2Temp) / sizeof(swADC2Temp[0]);
//	printf("array_size = %d\r\n", array_size_ADC2Temp);
#endif // D_USE_ADC2TEMP_TBL
}


void get_volt_curr_adc(void)
{
	for(uint8_t i=0; i < 3; i++)
	{
		HAL_ADC_Start(&hadc2);
		while(HAL_ADC_PollForConversion(&hadc2, 10) != HAL_OK);
		adc_val2[i] = HAL_ADC_GetValue(&hadc2); // 0 : voltage, 1 : current
	}
	HAL_ADC_Stop(&hadc2);
	adc_voltage_val = ((double)adc_val2[0])/ADC_MAX_VALUE*REF_VOLTAGE*VOLTAGE_GAIN; // calculate module voltage
	adc_Lcurrent_val_temp = ((double)adc_val2[1])/ADC_MAX_VALUE*REF_VOLTAGE; // adc output voltage
	adc_Lcurrent_val = (adc_Lcurrent_val_temp-adc_Lcurrent_init_val)/(LOW_CURRENT_CONSTANT*CURRENT_GAIN);
	adc_Hcurrent_val_temp = ((double)adc_val2[2])/ADC_MAX_VALUE*REF_VOLTAGE; // adc output voltage
	adc_Hcurrent_val = (adc_Hcurrent_val_temp-adc_Hcurrent_init_val)/(LOW_CURRENT_CONSTANT*CURRENT_GAIN);
	if(adc_Hcurrent_val>-0.05 && adc_Hcurrent_val < 0.05)
	{
		adc_Hcurrent_val = 0;
	}
}

/* USER CODE END 1 */
