/*
 * debug.c
 *
 *  Created on: Nov 27, 2023
 *      Author: SH Chae
 */

#define	DEBUG_C_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "main.h"
#include "usart.h"
#include "adc.h"
#include "can_protocol.h"
#include "debug.h"

#define LOG_BUFFER_SIZE 1500 // Buffer Size to display log
#define MAX_UART_TX_SIZE 20 // UART 한 번에 전송 가능한 최대 데이터 양. 필요에 따라 크기를 조정 가능

volatile uint8_t txBuffer[LOG_BUFFER_SIZE]; // 출력할 문자열을 저장하는 버퍼
volatile uint16_t txBufferLength = 0;   // 버퍼에 저장된 문자열의 길이를 나타내는 변수

// 버퍼에 문자열 추가하는 함수
void addToTxBuffer(uint8_t* pdata, uint16_t length)
{
    for (uint16_t i = 0; i < length; i++)
    {
        if (txBufferLength < LOG_BUFFER_SIZE)
        {
            txBuffer[txBufferLength] = pdata[i];
            txBufferLength++;
        }
        else
        {
            // 버퍼에 더 이상 공간이 없는 경우 처리할 내용을 여기에 추가
            // 예를 들어, 오버플로우 방지를 위한 처리 등
            break;
        }
    }
}

// Main 함수에서 UART를 통해 버퍼 내용을 내보내는 함수
void sendBufferViaUART(void)
{
    if (txBufferLength > 0)
    {
    	uint16_t bytesToSend = (txBufferLength > MAX_UART_TX_SIZE) ? MAX_UART_TX_SIZE : txBufferLength;
        HAL_UART_Transmit(&C_UART_DEBUG_CH, txBuffer, bytesToSend, 10);
        // 전송한 만큼 버퍼를 앞으로 당겨줌
        for (uint16_t i = bytesToSend; i < txBufferLength; i++) {
            txBuffer[i - bytesToSend] = txBuffer[i];
        }
        txBufferLength -= bytesToSend; // 전송한 만큼 버퍼 길이를 감소시킴
    }
}

#ifdef D_UART_PRINTF
int _write(int file, uint8_t* pdata, uint16_t length)
{
//	HAL_GPIO_WritePin(LED0_GPIO_Port, LED0_Pin, GPIO_PIN_SET);	// LED0
	//HAL_UART_Transmit(&C_UART_DEBUG_CH, pdata, length, 10);
	addToTxBuffer(pdata, length - 1); // NULL 문자를 포함하지 않도록 길이 조정
//	HAL_GPIO_WritePin(LED0_GPIO_Port, LED0_Pin, GPIO_PIN_RESET);	// LED0
	return length;
}
#endif // D_UART_PRINTF

void Debug_Init(void)
{
	MappingFunctionAdd(&mapping[0], "help", 	&Help_Function,		0);
	MappingFunctionAdd(&mapping[1], "candbg",	&CAN_Debug_OnOff,	1);
	MappingFunctionAdd(&mapping[2], "tv",	&Set_Bal_Target_Volt,	1);
}

void Help_Function(void)
{
	printf("===== help ======\r\n");
	printf("candbg(onoff) : param count: 1, ex) candbg(1)\r\n");
	printf("tv(mv) : param count: 1 ex) tv(2000)\r\n");
}

void Set_Bal_Target_Volt(uint16_t uw_target_volt)
{
	uw_test_target_volt = uw_target_volt;
	printf("Set Bal Volt = %d\r\n", uw_target_volt);
}

void CAN_Debug_OnOff(uint16_t on_off_flag)
{
	if(on_off_flag == ON)
	{
		can_dbg_flag = ON;
		printf("Debug: CAN On\r\n");
	}
	else
	{
		can_dbg_flag = OFF;
		printf("Debug: CAN Off\r\n");
	}
}

// 매핑 함수 등록
void MappingFunctionAdd(FunctionMapping *mapping, char *name, void (*function_ptr)(), uint8_t num_params)
{
    strcpy(mapping->name, name);
    mapping->function_ptr = function_ptr;
    mapping->num_params = num_params;
}

// 매핑된 함수 호출
uint8_t CallMappedFunction(FunctionMapping *mapping, char *name, uint8_t *params)
{
    char function_name[50];
    int parameters[5]; // 최대 5개의 파라미터로 가정
    uint8_t ret_val = 0;

    // 함수 이름과 파라미터 분리
    int num_params = sscanf(name, "%[^()](%d,%d,%d,%d,%d,%d,%d,%d,%d,%d)", function_name, &parameters[0], &parameters[1], &parameters[2], &parameters[3], &parameters[4]);

//    printf("Function name: %s %s\n", function_name, mapping->name);
    num_params--; // reduce 1 because of name
    if (strcmp(mapping->name, function_name) == 0)
    {
		if ((num_params) == mapping->num_params)
		{
           switch (num_params) {
                case 0:
                    ((void (*)())(mapping->function_ptr))();
                    ret_val = 1;
                    break;
                case 1:
                    ((void (*)())(mapping->function_ptr))(parameters[0]);
                    ret_val = 1;
                    break;
                case 2:
                    ((void (*)())(mapping->function_ptr))(parameters[0], parameters[1]);
                    ret_val = 1;
                    break;
                case 3:
                    ((void (*)())(mapping->function_ptr))(parameters[0], parameters[1], parameters[2]);
                    ret_val = 1;
                    break;
                case 4:
                    ((void (*)())(mapping->function_ptr))(parameters[0], parameters[1], parameters[2], parameters[3]);
                    ret_val = 1;
                    break;
                case 5:
                    ((void (*)())(mapping->function_ptr))(parameters[0], parameters[1], parameters[2], parameters[3], parameters[4]);
                    ret_val = 1;
                    break;
                // 필요에 따라 추가적인 파라미터 처리를 여기에 추가할 수 있습니다.
                default:
                    ret_val = 1;
                    printf("Too many parameters for function '%s'.\r\n", function_name);
                    break;
            }
		}
		else
		{
            ret_val = 1;
			printf("Parameter count mismatch for function '%s'.%d %d\r\n", function_name, num_params, mapping->num_params);
		}
    }
    else
    {
//        printf("Function '%s' not found.\r\n", function_name);
    }
    return ret_val;
}
