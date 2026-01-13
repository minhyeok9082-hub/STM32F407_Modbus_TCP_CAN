/*
 * TASK.h
 *
 *  Created on: Nov 11, 2023
 *      Author: User
 */


#ifndef TASK_H
#define TASK_H


#ifdef __cplusplus
 extern "C" {
#endif


#include "stdint.h"
#include "stdio.h"
#include "stdbool.h"
#include "ltc681x.h"

#define ENABLED 1
#define DISABLED 0

#define EKF_FUNCTION 1

#define TOTAL_IC 		1//!<number of ICs in the daisy chain
#define CELL_CHANNELS 	12
#define TEMP_CHANNELS   4
#define EMPTY_CHANNELS 	5
#define CELL_CH		  	CELL_CHANNELS-EMPTY_CHANNELS
#define OV_THRESHOLD 	41000	 // Over Voltage Threshold ADC Code. LSB = 0.0001
#define UV_THRESHOLD 	28000 	// Under Voltage Threshold ADC Code. LSB = 0.0001

#define REG_ALL 0
#define REG_1 1
#define REG_2 2
#define REG_3 3
#define REG_4 4
#define REG_5 5
#define REG_6 6

#define DCTO_DIS	0x00
#define DCTO_1m		0x20
#define DCTO_2m		0x30
#define DCTO_3m		0x40
#define DCTO_4m		0x50
#define DCTO_5m		0x60
#define DCTO_1h		0xC0
#define DCTO_2h		0xF0

#define check_time 60
 /*	Unit : second
  * DCTO
  * Balancing off --> Voltage Check --> Balancing on
  */

#define odd 	1
#define even	0
#define balancing_vol_dif 35
#define end_bal_vol_dif 10

 typedef struct
{
	uint16_t volt[CELL_CH];
	double temp[TEMP_CHANNELS];
	bool CBF[CELL_CH+2]; // Cell Balance Flag
} cell_variable;

typedef enum status{
	IDEL_STATE,
	SENSING_STATE, // Maximum 10ms
	SENSING_Temperautre,
	CAN_TX_STATE_100ms,
	CAN_TX_STATE_1s,
	CAN_TX_STATE_1s_BAL,
	CAN_TX_STATE_ALL,
	CAN_RX_STATE,
	SLEF_SET_BALANCING,
	CHECK_BALANCING,
	CMD_CLR_BALANCING,
	STOP_BALANCING,
	CAL_STATUS,
	STATE_MODBUS_POLL,
	STATE_MODBUS_UPDATE,



}Main_status;

typedef struct timer{
	uint8_t _10ms;
	uint8_t s;
	uint8_t m;
	uint8_t h;
	uint8_t d;
}Time_Variable;


/* refer datasheet Table.52 */
typedef struct ltc6811_register{
	bool GPIO[5];
	bool REFON;
	bool DTEN;
	bool ADCOPT;
	bool DCC[12];
	bool DCTO[4];
//	uint8_t SCTL[12];
//	uint8_t PWM[12];
}LTC6811_R;

#undef EXTERN
#ifdef TASK_C_
#define EXTERN
const uint8_t ADC_OPT = ADC_OPT_DISABLED; 					// ADC Mode option bit
const uint8_t ADC_CONVERSION_MODE = MD_7KHZ_3KHZ; 			// ADC Mode
const uint8_t ADC_DCP = DCP_ENABLED; // DCP_DISABLED; 		// Discharge Permitted

const uint8_t CELL_CH_TO_CONVERT = CELL_CH_ALL; 			// Channel Selection for ADC conversion
const uint8_t AUX_CH_TO_CONVERT = AUX_CH_ALL; 				// Channel Selection for ADC conversion
const uint8_t STAT_CH_TO_CONVERT = STAT_CH_ALL; 			// Channel Selection for ADC conversion
const uint8_t SEL_ALL_REG  = REG_ALL; 							// Register Selection
const uint8_t SEL_REG_A = REG_1; 							// Register Selection
const uint8_t SEL_REG_B = REG_2; 							// Register Selection

//for LTC6813
//bool dccBits_b[7]  = {false,false,false,false,false,false,false}; // Discharge cell switch //Dcc 0,13,14,15
//bool gpioBits_b[4] = {false,false,false,false};     // GPIO Pin Control    // Gpio 6,7,8,9

bool REFON = true;      // Reference Powered Up Bit
bool ADCOPT = false;    // ADC Mode option bit
// GPIO Pin Control // Gpio 1,2,3,4,5
bool gpioBits_a[5] = {true,true,true,true,false};
// DisCharge Cell x //Dcc 1,2,3,4,5,6,7,8,9,10,11,12
bool dccBits_a[12] = {false,false,false,false,false,false,false,false,false,false,false,false};
bool dctoBits[4] = {false,false,false,false};
/* DCTO : DisCharge Time Out Value 			*
 * Check the datasheet p.35 for setting		*/

uint8_t B_flag = 0;
// 0 : idle
// 1 : standalone cell balancing
// 2 : command cell balancing

const uint16_t UV = 14500; // Under voltage Comparison Voltage
const uint16_t OV = 28500; // Over voltage Comparison Voltage

uint32_t _10msec_counter = 0;
uint16_t cell_dff_bal = 50; // Unit : mV
Time_Variable t;
Main_status BMS_Status;

cell_asic bms_ic[TOTAL_IC];
cell_variable buf_var[TOTAL_IC];
uint16_t temp_temp[TOTAL_IC][TEMP_CHANNELS];
uint16_t cell_sum = 0;
uint16_t max_vol = 0;
uint16_t min_vol = 0;
uint16_t avg_vol = 0;
uint16_t vol_dif = 0; // for doing standalone balancing behavior
uint8_t vol_max_num = 0;
uint8_t vol_min_num = 0;
uint8_t error = 0;
uint32_t conv_time = 0;
uint8_t fault_code = 0;
LTC6811_R reg_6811[TOTAL_IC];
bool check_ltc_timer_flag = false;
#else //TASK_C_
#define EXTERN extern
EXTERN bool FDRF;    // Force Digital Redundancy Failure Bit
EXTERN bool DTMEN;    // Enable Discharge Timer Monitor
EXTERN bool psBits[2]; // Digital Redundancy Path Selection//ps-0,1
EXTERN const uint8_t ADC_OPT; 					// ADC Mode option bit
EXTERN const uint8_t ADC_CONVERSION_MODE; 			// ADC Mode
#if(test_para)
EXTERN const uint8_t ADC_DCP; // DCP_DISABLED; 		// Discharge Permitted
#else
EXTERN const uint8_t ADC_DCP;
#endif

EXTERN const uint8_t CELL_CH_TO_CONVERT; 			// Channel Selection for ADC conversion
EXTERN const uint8_t AUX_CH_TO_CONVERT; 				// Channel Selection for ADC conversion
EXTERN const uint8_t STAT_CH_TO_CONVERT; 			// Channel Selection for ADC conversion
EXTERN const uint8_t SEL_ALL_REG; 							// Register Selection
EXTERN const uint8_t SEL_REG_A; 							// Register Selection
EXTERN const uint8_t SEL_REG_B; 							// Register Selection

//for LTC6813
//bool dccBits_b[7]  = {false,false,false,false,false,false,false}; // Discharge cell switch //Dcc 0,13,14,15
//bool gpioBits_b[4] = {false,false,false,false};     // GPIO Pin Control    // Gpio 6,7,8,9

EXTERN bool REFON;      // Reference Powered Up Bit
EXTERN bool ADCOPT;    // ADC Mode option bit
// GPIO Pin Control // Gpio 1,2,3,4,5
EXTERN bool gpioBits_a[5];
// DisCharge Cell x //Dcc 1,2,3,4,5,6,7,8,9,10,11,12
EXTERN bool dccBits_a[12];
/* DCTO : DisCharge Time Out Value 			*
 * Check the datasheet p.35 for setting		*/
EXTERN bool dctoBits[4];

EXTERN uint8_t B_flag;
// 0 : idle
// 1 : standalone cell balancing
// 2 : command cell balancing

EXTERN const uint16_t UV; // Under voltage Comparison Voltage
EXTERN const uint16_t OV; // Over voltage Comparison Voltage

EXTERN uint32_t _10msec_counter;
EXTERN uint16_t cell_dff_bal; // Unit : mV
EXTERN Time_Variable t;
EXTERN Main_status BMS_Status;

EXTERN cell_asic bms_ic[TOTAL_IC];
EXTERN cell_variable buf_var[TOTAL_IC];

EXTERN uint16_t cell_sum;
EXTERN uint16_t max_vol;
EXTERN uint16_t min_vol;
EXTERN uint16_t avg_vol;
EXTERN uint16_t vol_dif; // for doing standalone balancing behavior
EXTERN uint8_t vol_max_num;
EXTERN uint8_t vol_min_num;
EXTERN uint8_t error;
EXTERN uint32_t conv_time;

EXTERN LTC6811_R reg_6811[TOTAL_IC];
EXTERN bool check_ltc_timer_flag;
#endif //TASK_C_

EXTERN void wait_ms(uint32_t time);
EXTERN void ltc681x_init(void);
EXTERN void ltc681x_read_vol(void);
EXTERN void parsing_cell_vol(void);
EXTERN void init_func(void);
EXTERN void init_timer(void);
EXTERN void sensing_func(void);
EXTERN void check_error(int error);
EXTERN void Clear_discharge_transistor(void);
EXTERN void check_register(void);
EXTERN void check_Spin(void);
EXTERN void Cmd_balancing(void); // command balancing
EXTERN void Self_balancing(void); // self-balancing
EXTERN void check_ltc_timer(void);
EXTERN void check_balancing(void);
EXTERN void clear_variables(void);
EXTERN void check_cell_dif(uint16_t target_vol);
EXTERN void LTC6811_set_discharge(cell_variable Cells[],cell_asic *ic);
EXTERN void calculation_status(void);
EXTERN void Stop_balancing(void);
EXTERN void wait_us(uint32_t time);
void ltc681x_read_temp(void);
void sensing_temperature();
#ifdef __cplusplus
}
#endif

#endif
