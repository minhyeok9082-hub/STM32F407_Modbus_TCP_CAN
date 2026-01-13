/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "Task.h"
#include "version.h"
#include "debug.h"
#include "can_protocol.h"
#include "queue.h"
#include "G2p_EKF.h"
#include "modbus_tcp.h"

#define USE_LWIP_PROCESS 1
#define MODBUS_POLL_TICKS 2  // 20ms
#define MODBUS_UPDATE_TICKS 10 // 100ms


#include "enc28j60.h"
#include "../App/lwip.h"
#include "tcp_echo.h"


/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "can.h"
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"



/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#ifdef D_INPUT_DEBUG
#define MAX_COMMAND_LENGTH 30
uint8_t uart_rx_data;
char inputBuffer[MAX_COMMAND_LENGTH] = {0, };
#endif // D_INPUT_DEBUG

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_NVIC_Init(void);
/* USER CODE BEGIN PFP */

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
  HAL_GPIO_WritePin(MODBUS_RESET_GPIO_Port, MODBUS_RESET_Pin, GPIO_PIN_RESET);
  HAL_Delay(5);
  HAL_GPIO_WritePin(MODBUS_RESET_GPIO_Port, MODBUS_RESET_Pin, GPIO_PIN_SET);
  HAL_Delay(5);
  MX_DMA_Init();
  MX_SPI2_Init();
  MX_CAN2_Init();
  MX_ADC2_Init();
  MX_UART4_Init();
  MX_TIM6_Init();
  MX_TIM1_Init();
  MX_SPI1_Init();


  /* Initialize interrupts */
  MX_NVIC_Init();
  /* USER CODE BEGIN 2 */
  CAN_RX_init();
  init_func();
#ifdef D_UART_DMA
  HAL_UART_Receive_DMA (&C_UART_DEBUG_CH, &uart_rx_data, 1);
#else // D_UART_DMA
  HAL_UART_Receive_IT(&C_UART_DEBUG_CH, &uart_rx_data,1);
#endif // D_UART_DMA
  HAL_TIM_Base_Start_IT(&htim6);	// Start Interrupt Timer6

#ifdef D_INPUT_DEBUG
  Debug_Init();
#endif // D_INPUT_DEBUG
  printf("===== MODULE BMS ======\r\n");
  printf("FW Ver: %d.%d.%d\r\n", FW_VERSION_MAJOR, FW_VERSION_MINOR, FW_VERSION_PATCH);

#if USE_LWIP_PROCESS
  MX_LWIP_Init();
  tcp_echo_init();
  modbus_tcp_init();
#endif

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
//	  ltc681x_read_vol();
	  switch(dequeue(&Q))
	  {
		  case IDEL_STATE :
								  	  break;
		  case SENSING_STATE :
			  	  	  	  	  	  	  sensing_func();
									  break;
		  case SENSING_Temperautre :
			  	  	  	  	  	  	  sensing_temperature();
									  break;
		  case CAL_STATUS :
									  calculation_status();
									  break;
		  case CAN_TX_STATE_100ms :
									  can_100ms_trans();
									  break;

		  case CAN_TX_STATE_1s :
			 	  	  	  	  	  	  _1s_function();
									  break;

		 /* case CAN_TX_STATE_1s_BAL :
									  can_1s_trans_bal();
									  break;*/
		  case CAN_RX_STATE :
									  can_response();
									  break;
		  case CAN_TX_STATE_ALL :
									  can_response_request();
									  break;
		  case STATE_MODBUS_POLL :
                                      #if USE_LWIP_PROCESS
									  MX_LWIP_Process();
									  modbus_tcp_poll();
                                      #endif
									  break;
		  case STATE_MODBUS_UPDATE :
                                      #if USE_LWIP_PROCESS
									  modbus_set_reg0(can_0x405_val0);
                                      #endif
									  break;

		  case SLEF_SET_BALANCING :
			  	  	  	  	  	  	  Self_balancing();
			  	  	  	  	  	  	  break;
		  case CHECK_BALANCING :
			  	  	  	  	  	  	  check_balancing();
			  	  	  	  	  	  	  break;
		  case CMD_CLR_BALANCING :
			  	  	  	  	  	  	  Clear_discharge_transistor();
			  	  	  	  	  	  	  break;
		  case STOP_BALANCING :
									  Stop_balancing();
									  break;
		  default :
									  break;

	  }

#ifdef D_UART_PRINTF
	  // Transfer data in buffer to UART
	  sendBufferViaUART();
#endif // D_UART_PRINTF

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 96;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void)
{
  /* CAN2_RX0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(CAN2_RX0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(CAN2_RX0_IRQn);
  /* TIM6_DAC_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
  /* DMA1_Stream2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);
}

/* USER CODE BEGIN 4 */

void CAN_RX_init(void)
{
  sFilterConfig.FilterBank = 17;
  sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
  sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
  sFilterConfig.FilterIdHigh = 0x0000;
  sFilterConfig.FilterIdLow = 0x0000;
  sFilterConfig.FilterMaskIdHigh = 0x0000;              // All Address
  sFilterConfig.FilterMaskIdLow = 0x0000;
  sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;
  sFilterConfig.FilterActivation = ENABLE;
  sFilterConfig.SlaveStartFilterBank = 15;

  if (HAL_CAN_ConfigFilter(&hcan2, &sFilterConfig) != HAL_OK)
  {
    /* Filter configuration Error */
    Error_Handler();
  }
  /* Can Start */
  if (HAL_CAN_Start(&hcan2) != HAL_OK)
  {
    /* Start Error */
    Error_Handler();
  }
  /* Activate CAN RX notification */
  if (HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
  {
    /* Notification Error */
    Error_Handler();
  }
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *CanHandle)
{
//  printf("%s\r\n", __FUNCTION__);
  /* Get RX message */
  if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &can2RxHeader, can2Rx0Data) != HAL_OK)
  {
    /* Reception Error */
    Error_Handler();
  }
  enqueue(&Q,CAN_RX_STATE);
}


//void HAL_WWDG_EarlyWakeupCallback(WWDG_HandleTypeDef* hwwdg)
//{
//    HAL_WWDG_Refresh(hwwdg); /* Add watchdog */
//}

void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
  printf("%s\r\n", __FUNCTION__);
}


//10ms Timer
#define rest_time_m 1

uint16_t	ulTim1Cnt = 0;
uint16_t	ulTim6Cnt = 0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM6)
	{
		ulTim6Cnt++;
	}

	if(B_flag)
	{
		if(check_ltc_timer_flag)
			t._10ms++;
#ifdef D_CHECK_BLANCING
		if(t.s==10)
		{
			enqueue(&Q,CHECK_BALANCING);
			t.s = 0;
		}
#endif // D_CHECK_BLANCING
	}
	_10msec_counter++;

	if((_10msec_counter%5) == 0) // 50ms
	{
		enqueue(&Q,SENSING_STATE);
	}
	if((_10msec_counter%10) == 0) // 100ms
	{
		enqueue(&Q,SENSING_Temperautre);
	}

	if((_10msec_counter%100) == 0) // 1000ms
	{
		enqueue(&Q,CAL_STATUS);
	}
	if((_10msec_counter % MODBUS_POLL_TICKS) == 0)
	{
		enqueue(&Q, STATE_MODBUS_POLL);
	}
	if((_10msec_counter % MODBUS_UPDATE_TICKS) == 0)
	{
		enqueue(&Q, STATE_MODBUS_UPDATE);
	}
	/*fault code list**
	 * 1 : Over voltage
	 * 2 : Under voltage
	 * 3 : Over temperature
	 * 4 : Under temperature
	 * 5 : Over current
	 * 6 : Balancing break
	 * */
	if(((_10msec_counter % 100) == 0)&&(!fault_code)) // 1000ms
	{
		HAL_GPIO_TogglePin(GPIOC, LED_Pin);	// CAN_LED
	}
	else if(((_10msec_counter % 20) == 0)&&(fault_code))
	{
		HAL_GPIO_TogglePin(GPIOC, LED_Pin);	// CAN_LED
	}
	if(t._10ms >=100) // 1s
	{
		t._10ms = 0;
		t.s++;
		if(t.s >= 60) // 60s
		{
			t.s = 0;
			t.m++;
			if(t.m >= 60) // 60m
			{
				t.m = 0;
				t.h++;
				if(t.h > 24) //24h
				{
					t.h = 0;
					t.d++;
				}
			}
		}
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
#ifdef D_INPUT_DEBUG
	static uint8_t idx = 0;

	if (huart->Instance == C_UART_DEBUG_INSTANCE)
	{
		HAL_UART_Transmit(&C_UART_DEBUG_CH, &uart_rx_data, 1, 100);	// Output input data as is to the terminal
		inputBuffer[idx++] = uart_rx_data;
		if((uart_rx_data == '\n') || (uart_rx_data == '\r'))
		{
			uint8_t find_result = 0;
			inputBuffer[idx-1] = '\0'; //  Complete string by adding null character
			idx = 0; // initialize idx

			//printf("completed\r\n");
			uint8_t params[5]; // i锟斤拷锟斤拷O锟斤拷i锟斤拷锟斤拷 5i锟斤拷锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷 i锟斤拷锟斤拷A锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷I锟斤拷i锟斤拷? i锟斤拷锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷i锟斤拷锟斤拷
			for(int i = 0; i < C_NUM_MAPPING_FUNCTION; i++)
			{
				find_result = CallMappedFunction(&mapping[i], inputBuffer, params);
				if(find_result == 1)
				{
					break;
				}
				else if(i == (C_NUM_MAPPING_FUNCTION-1))
				{
					printf("Function not found.\r\n");
				}
			}

		}
		HAL_UART_Receive_DMA(&C_UART_DEBUG_CH, &uart_rx_data, 1);		// Ready to receive next data
	}
#endif// D_INPUT_DEBUG
}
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
//  HAL_CAN_DeInit(&hcan2);
  while (1)
  {
//	  break;
//	  NVIC_SystemReset();
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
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
