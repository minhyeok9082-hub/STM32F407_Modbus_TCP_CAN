/*
 * TASK.C
 *
 *  Created on: Nov 11, 2023
 *      Author: User
 */

#define TASK_C_

#include "main.h"
#include "ltc681x.h"
#include "stdbool.h"
#include "gpio.h"
#include "spi.h"
#include "can.h"
#include "can_protocol.h"
#include "adc.h"
#include "queue.h"
#include "G2p_EKF.h"
#include "tim.h"
#include "Task.h"

#define OV 4100
#define UV 2800
#define UT -10.0
#define OT 60.0
#define OC 300.0
#define SET_VOLTAGE_DIFF_SAFETY 300 // mV

void test_ltc6811(void)
{
	error = -1;
	while(error != 0)
	{
		wakeup_sleep(TOTAL_IC);
		error = LTC681x_run_cell_adc_st(CELL,TOTAL_IC,bms_ic, ADC_CONVERSION_MODE, ADCOPT);
		check_error(error);

		wakeup_sleep(TOTAL_IC);
		error = LTC681x_run_cell_adc_st(AUX,TOTAL_IC, bms_ic, ADC_CONVERSION_MODE, ADCOPT);
		check_error(error);

		wakeup_sleep(TOTAL_IC);
		error = LTC681x_run_cell_adc_st(STAT,TOTAL_IC, bms_ic, ADC_CONVERSION_MODE, ADCOPT);
		check_error(error);
	}
}

void init_func(void)
{
	ltc681x_init();
	initial_GPIO();
	initial_can_address();
	Current_offset();
	init_timer();
	queue_clear();
	G2p_EKF_initialize();
}


void Check_voltage_safety(void)
{
	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CH; i++)
		{
			if(buf_var[j].volt[i]>OV)
			{
				fault_code = 1;
			}
			else if(buf_var[j].volt[i]<UV)
			{
				fault_code = 2;
			}
		}
	}

	if(abs(adc_Hcurrent_val)>OC)
	{
		fault_code = 5;
	}
	if(vol_dif > SET_VOLTAGE_DIFF_SAFETY)
	{
		fault_code = 6;
	}
	if(fault_code != 0)
	{
		Relay_Positive_Off();
		Relay_Nagative_Off();
		Relay_Pre_Off();
	}
}
void check_temp_safety(void)
{
	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<TEMP_CHANNELS; i++)
		{
			if(buf_var[j].temp[i]>OT)
			{
				fault_code = 3;
			}
			if(buf_var[j].temp[i]<UT)
			{
				fault_code = 4;
			}

		}
	}
	if(fault_code != 0)
	{
		Relay_Positive_Off();
		Relay_Nagative_Off();
		Relay_Pre_Off();
	}
}

void sensing_func(void)
{
	ltc681x_read_vol();
	get_volt_curr_adc();
	Check_voltage_safety();
//	LTC681x_clrcell();
//	LTC681x_clraux();
}




void calculation_status(void)
{
	G2p_EKF_U.Voltage = ((double)cell_sum)/1000.0;
	if(adc_Hcurrent_val<0.2 && adc_Hcurrent_val>-0.2)
		G2p_EKF_U.Current = 0;
	else
		G2p_EKF_U.Current = adc_Hcurrent_val*(-1);
	G2p_EKF_U.Temperature = 25.0;//avg_temp;
	G2p_EKF_step();
}

void check_ltc_timer(void)
{
	for(uint8_t current_ic = 0; current_ic < TOTAL_IC; current_ic++)
	{
		if((!reg_6811[current_ic].DCTO[0])&&(!reg_6811[current_ic].DCTO[1])&&(!reg_6811[current_ic].DCTO[2])&&(!reg_6811[current_ic].DCTO[3]))
			check_ltc_timer_flag = true;
		else
			check_ltc_timer_flag = false;
	}
}

void init_timer(void)
{
	t._10ms = 0;
	t.s = 0;
	t.m = 0;
	t.h = 0;
	t.d = 0;
}



void check_error(int error)
{
  if (error == -1)
  {
//    printf("A PEC error was detected in the received data");
  }
}

void wait_ms(uint32_t time)
{
  HAL_Delay(time);
}

//uint32_t init_time = 0;
void wait_us(uint32_t time)
{
	__HAL_TIM_SET_COUNTER(&htim1, 0);
	while((__HAL_TIM_GET_COUNTER(&htim1))<time);
}

void ltc681x_init(void)
{
//	LTC681x_init_cfg(TOTAL_IC, bms_ic);
//	LTC681x_reset_crc_count(TOTAL_IC, bms_ic);
//	LTC681x_init_reg_limits(TOTAL_IC, bms_ic);
//
//	wakeup_sleep(TOTAL_IC);
//	LTC681x_wrcfg(TOTAL_IC, bms_ic);



	LTC681x_init_cfg(TOTAL_IC, bms_ic);
	for (uint8_t current_ic = 0; current_ic<TOTAL_IC;current_ic++)
	{
		LTC681x_set_cfgr(current_ic,bms_ic,REFON,ADCOPT,gpioBits_a,dccBits_a, dctoBits, UV, OV);
	}
	LTC681x_set_cfgr_refon(TOTAL_IC, bms_ic,1);
	LTC681x_reset_crc_count(TOTAL_IC, bms_ic);
	LTC681x_init_reg_limits(TOTAL_IC, bms_ic);

	wakeup_sleep(TOTAL_IC);
	LTC681x_wrcfg(TOTAL_IC, bms_ic); // Write into Configuration Register
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdcfg(TOTAL_IC,bms_ic); // Read Configuration Register
	check_error(error);
	check_register();
	clear_variables();
}


void reset_aux_reg(void)
{
	LTC681x_init_cfg(TOTAL_IC, bms_ic);
	for (uint8_t current_ic = 0; current_ic<TOTAL_IC;current_ic++)
	{
		LTC681x_set_cfgr(current_ic,bms_ic,REFON,ADCOPT,gpioBits_a,dccBits_a, dctoBits, UV, OV);
	}
	LTC681x_set_cfgr_refon(TOTAL_IC, bms_ic,1);
	LTC681x_reset_crc_count(TOTAL_IC, bms_ic);
	LTC681x_init_reg_limits(TOTAL_IC, bms_ic);

	wakeup_sleep(TOTAL_IC);
	LTC681x_wrcfg(TOTAL_IC, bms_ic); // Write into Configuration Register
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdcfg(TOTAL_IC,bms_ic); // Read Configuration Register
}

void ltc681x_read_reg(void)
{
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdcfg(TOTAL_IC,bms_ic); // Read Configuration Register
	check_error(error);
}

void ltc681x_read_status_reg(void)
{
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdstat(SEL_ALL_REG,TOTAL_IC,bms_ic); // Set to read back all status registers
	check_error(error);
}

int8_t error_temp = 0;
#define temp_ch1_offset 325 //+325
#define temp_ch3_offset 40 //-40
#define temp_ch4_offset 40 //-40
void ltc681x_read_temp(void)
{
//	check_register();

//	wakeup_sleep(TOTAL_IC);
	LTC681x_adax(ADC_CONVERSION_MODE , AUX_CH_ALL);
	LTC681x_pollAdc();
	wakeup_idle(TOTAL_IC);
	error_temp = LTC681x_rdaux(REG_ALL, TOTAL_IC, bms_ic);
	///////////////////////////
	/* Read CMU1 Temperature */
	///////////////////////////

	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<TEMP_CHANNELS; i++)
		{
			temp_temp[j][i] = (bms_ic[j].aux.a_codes[i]);
			if(temp_temp[j][i] == 0xFFFF)
			{
				temp_temp[j][i] = 0;	//No connection, conversion 65536 -> 0
			}
		}
	}

	temp_temp[0][0] = (temp_temp[0][0] - temp_ch1_offset)/10;
	temp_temp[0][1] /=10;
	temp_temp[0][2] = (temp_temp[0][2] + temp_ch3_offset)/10;
	temp_temp[0][3] = (temp_temp[0][3] + temp_ch4_offset)/10;
	/* Conversion CMU Temperature */
	for(int i=0; i<4; i++)
	{
		buf_var[0].temp[i] = ((4200*298.15) / (4200 + log(((double)temp_temp[0][i] / 1000) / (3 - ((double)temp_temp[0][i] / 1000)))*298.15))-273.15;
	}

}

void sensing_temperature()
{
	check_register();
    ltc681x_read_temp();
//    check_temp_safety();
}
void ltc681x_read_vol(void)
{
	wakeup_idle(TOTAL_IC);
	LTC681x_adcv(ADC_CONVERSION_MODE, ADC_DCP, CELL_CH_TO_CONVERT); // Start Cell ADC Measurement
	conv_time = LTC681x_pollAdc();
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdcv(SEL_ALL_REG , TOTAL_IC, bms_ic); // Read Cell Voltage Registers
	check_error(error);

	parsing_cell_vol();
}




void parsing_cell_vol(void)
{
	cell_sum = 0;
	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CHANNELS; i++)
		{
			if(bms_ic[j].cells.c_codes[i] == 0xFFFF)
			{
				bms_ic[j].cells.c_codes[i] = 0;  //No connection, conversion 65536 -> 0
			}
			if(i < 4)
			{
				buf_var[j].volt[i] = bms_ic[j].cells.c_codes[i];
			}
			else if ((6<=i)&&(i<10))
			{
				buf_var[j].volt[i-2] = bms_ic[j].cells.c_codes[i];
			}

		}
	}
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CH; i++)
		{
			if(buf_var[j].volt[i]%10 >5)
			{
				buf_var[j].volt[i] = (buf_var[j].volt[i]/10)+1;
			}
			else
			{
				buf_var[j].volt[i] = buf_var[j].volt[i]/10;
			}
			cell_sum += buf_var[j].volt[i];
		}
	}

    avg_vol = cell_sum/((CELL_CH)*TOTAL_IC);

	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CH; i++)
		{
			if((i|j)==0)
			{
				max_vol=min_vol=buf_var[j].volt[i];
				vol_max_num = vol_min_num = i+1+10*j;
			}
			else if(buf_var[j].volt[i]>max_vol)
			{
				max_vol = buf_var[j].volt[i];
				vol_max_num = i+1+10*j;
			}
			else if(buf_var[j].volt[i]<min_vol)
			{
				min_vol = buf_var[j].volt[i];
				vol_min_num = i+1+10*j;
			}
		}
	}
	vol_dif = max_vol - min_vol;
}

void clear_variables(void)
{
	for(uint8_t j=0; j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CHANNELS; i++)
		{
			bms_ic[j].cells.c_codes[i] = 0;
		}
	}
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CH; i++)
		{
			 buf_var[j].volt[i] = 0;
			 buf_var[j].CBF[i] = 0;
		}
	}
	cell_sum = 0;
	max_vol = 0;
	min_vol = 0;
	avg_vol = 0;
}



void LTC6811_set_discharge(cell_variable Cells[],cell_asic *ic)
{
	uint8_t CFGR4[TOTAL_IC] = {0,};
	uint8_t CFGR5[TOTAL_IC];
	for(uint8_t k=0;k<TOTAL_IC;k++)
	{
		CFGR5[k] = DCTO_1m;
	}
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<8; i++)
		{
			if(Cells[j].CBF[i])
			{
				CFGR4[j] += (1 << i);
			}
		}
		for(uint8_t i = 8; i<CELL_CH+2;i++)
		{
			if(Cells[j].CBF[i])
			{
				CFGR5[j] += (1 << (i-8));
			}
		}
	}
	for(uint8_t i=0; i<TOTAL_IC;i++)
	{
		ic[i].config.tx_data[4] = CFGR4[i];
		ic[i].config.tx_data[5] = CFGR5[i];
	}
}

void check_cell_dif(uint16_t target_vol)
{
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CH; i++)
		{
			 if(buf_var[j].volt[i] > target_vol)//Target_Voltage)
			 {
				 if(i<5)
					 buf_var[j].CBF[i] = true;
				 else
					 buf_var[j].CBF[i+1] = true;
			 }
			 else
			 {
				 if(i<5)
					 buf_var[j].CBF[i] = false;
				 else
					 buf_var[j].CBF[i+1] = false;
			 }
		}
	}

	BMS_BAL_STATUS[0] = 0;
	BMS_BAL_STATUS[1] = 0;
	BMS_BAL_STATUS[2] = 0;
	if(buf_var[0].CBF[0] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00000001;// Cell 1
	}
	if(buf_var[0].CBF[1] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00000010;// Cell 2
	}
	if(buf_var[0].CBF[2] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00000100;// Cell 3
	}
	if(buf_var[0].CBF[3] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00001000;// Cell 4
	}
	if(buf_var[0].CBF[4] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00010000;// Cell 5
	}
	if(buf_var[0].CBF[6] == 1)
	{
		BMS_BAL_STATUS[0] += 0b00100000;// Cell 6
	}
	if(buf_var[0].CBF[7] == 1)
	{
		BMS_BAL_STATUS[0] += 0b01000000;// Cell 7
	}
	if(buf_var[0].CBF[8] == 1)
	{
		BMS_BAL_STATUS[0] += 0b10000000;// Cell 8
	}
	if(buf_var[0].CBF[9] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00000001;// Cell 9
	}
	if(buf_var[0].CBF[10] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00000010;// Cell 10
	}
	if(buf_var[1].CBF[0] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00000100;// Cell 11
	}
	if(buf_var[1].CBF[1] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00001000;// Cell 12
	}
	if(buf_var[1].CBF[2] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00010000;// Cell 13
	}
	if(buf_var[1].CBF[3] == 1)
	{
		BMS_BAL_STATUS[1] += 0b00100000;// Cell 14
	}
	if(buf_var[1].CBF[4] == 1)
	{
		BMS_BAL_STATUS[1] += 0b01000000;// Cell 15
	}
	if(buf_var[1].CBF[6] == 1)
	{
		BMS_BAL_STATUS[1] += 0b10000000;// Cell 16
	}
	if(buf_var[1].CBF[7] == 1)
	{
		BMS_BAL_STATUS[2] += 0b00000001;// Cell 17
	}
	if(buf_var[1].CBF[8] == 1)
	{
		BMS_BAL_STATUS[2] += 0b00000010;// Cell 18
	}
	if(buf_var[1].CBF[9] == 1)
	{
		BMS_BAL_STATUS[2] += 0b00000100;// Cell 19
	}
	if(buf_var[1].CBF[10] == 1)
	{
		BMS_BAL_STATUS[2] += 0b00001000;// Cell 20
	}


}


void Self_balancing(void) // self-balancing
{
	if(!B_flag)
	{
		check_cell_dif(min_vol+balancing_vol_dif);
		LTC6811_set_discharge(buf_var,bms_ic);
		wakeup_sleep(TOTAL_IC);
		LTC681x_wrcfg(TOTAL_IC, bms_ic); // Write into Configuration Register
		B_flag = 1;
	}
}

uint8_t cnt_self_balancing = 0;
void check_register(void)
{
	wakeup_idle(TOTAL_IC);
	error = LTC681x_rdcfg(TOTAL_IC,bms_ic);
	for(int current_ic = 0; current_ic < TOTAL_IC; current_ic++)
	{
		for(int i = 0; i < 5; i++)
		{
			reg_6811[current_ic].GPIO[i] = (bool)((bms_ic[current_ic].config.rx_data[0]&(0b00001000<<i))>>(i+3));
		}
		if(!(reg_6811[current_ic].GPIO[0] && reg_6811[current_ic].GPIO[1]&&reg_6811[current_ic].GPIO[2]&&reg_6811[current_ic].GPIO[3]))
		{
			reset_aux_reg();
		}

		reg_6811[current_ic].REFON	= (bool)((bms_ic[current_ic].config.rx_data[0]&0b00000100)>>2);
		reg_6811[current_ic].DTEN 	= (bool)((bms_ic[current_ic].config.rx_data[0]&0b00000010)>>1);
		reg_6811[current_ic].ADCOPT = (bool)((bms_ic[current_ic].config.rx_data[0]&0b00000001)>>0);

		for(int i = 0; i<8;i++)
		{
			reg_6811[current_ic].DCC[i] = (bool)((bms_ic[current_ic].config.rx_data[4]&(0b00000001<<i))>>i);
		}
		for(int i = 0; i<4;i++)
		{
			reg_6811[current_ic].DCC[i+8] = (bool)((bms_ic[current_ic].config.rx_data[5]&((0b00000001)<<i))>>i);
		}
		for(int i = 0; i<4;i++)
		{
			reg_6811[current_ic].DCTO[i] = (bool)((bms_ic[current_ic].config.rx_data[5]&((0b00010000)<<i))>>(i+4));
		}
	}

	if(B_flag == 0)
	{
		if((vol_dif>balancing_vol_dif))//&&(vol_dif<300))
		{
			cnt_self_balancing++; //1 : 100ms
			if(cnt_self_balancing>1000) // 10s time delay
			{
				enqueue(&Q,SLEF_SET_BALANCING);
				cnt_self_balancing = 0;
			}
		}
	}
}

void check_balancing(void)
{
	if(B_flag)
	{
		check_ltc_timer();
		if(B_flag == 1) // Self Balancing Check
		{
			if(check_ltc_timer_flag) // LTC6811 Timer flag check (Done : true, doing : false)
			{
				B_flag = 0;
				init_timer();
				check_ltc_timer_flag = false;
				Clear_discharge_transistor();
				if(vol_dif>end_bal_vol_dif) // Self_balancing
				{
					enqueue(&Q,SLEF_SET_BALANCING);
				}
			}
		}
	}
}

void Clear_discharge_transistor(void) // Clear all discharge transistors
{
	wakeup_sleep(TOTAL_IC);
	LTC681x_clear_discharge(TOTAL_IC,bms_ic);
	LTC681x_wrcfg(TOTAL_IC,bms_ic);
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CHANNELS; i++)
		{
			buf_var[j].CBF[i] = false;
		}
	}
	init_timer();
}

void Stop_balancing(void)
{
	wakeup_sleep(TOTAL_IC);
	LTC681x_clear_discharge(TOTAL_IC,bms_ic);
	LTC681x_wrcfg(TOTAL_IC,bms_ic);
	for(uint8_t j=0;j<TOTAL_IC;j++)
	{
		for(uint8_t i=0; i<CELL_CHANNELS; i++)
		{
			buf_var[j].CBF[i] = false;
		}
	}
	BMS_BAL_STATUS[0] = 0;
	BMS_BAL_STATUS[1] = 0;
	BMS_BAL_STATUS[2] = 0;
	B_flag = 0;
	Target_Voltage = 0;
	init_timer();
}


