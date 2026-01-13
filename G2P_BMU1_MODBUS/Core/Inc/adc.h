/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file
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
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#define REF_VOLTAGE 	3300.0
#define CONSTANT_NTC 	4200.0
#define VOLTAGE_GAIN 	20.0
#define CURRENT_GAIN    0.68
#define LOW_CURRENT_CONSTANT 66.7
#define HIGH_CURRENT_CONSTANT 5.7
#define ADC_MAX_VALUE   4096.0

#define Multiplexer GPIOD
#define C1_CTL4 	GPIO_PIN_10
#define C1_CTL3 	GPIO_PIN_9
#define C1_CTL2 	GPIO_PIN_12
#define C1_CTL1 	GPIO_PIN_11
#define C2_CTL4 	GPIO_PIN_3
#define C2_CTL3 	GPIO_PIN_2
#define C2_CTL2 	GPIO_PIN_1
#define C2_CTL1 	GPIO_PIN_0

#undef EXTERN
#ifdef ADC_C_
#define EXTERN


int16_t		swADC2Temp[161][2] =
{		// ADC		Temp
/*0*/	{	3975	,	-50	},
/*1*/	{	3969	,	-49	},
/*2*/	{	3962	,	-48	},
/*3*/	{	3955	,	-47	},
/*4*/	{	3947	,	-46	},
/*5*/	{	3937	,	-45	},
/*6*/	{	3929	,	-44	},
/*7*/	{	3921	,	-43	},
/*8*/	{	3912	,	-42	},
/*9*/	{	3901	,	-41	},
/*10*/	{	3890	,	-40	},
/*11*/	{	3880	,	-39	},
/*12*/	{	3869	,	-38	},
/*13*/	{	3858	,	-37	},
/*14*/	{	3845	,	-36	},
/*15*/	{	3830	,	-35	},
/*16*/	{	3818	,	-34	},
/*17*/	{	3805	,	-33	},
/*18*/	{	3791	,	-32	},
/*19*/	{	3776	,	-31	},
/*20*/	{	3758	,	-30	},
/*21*/	{	3744	,	-29	},
/*22*/	{	3728	,	-28	},
/*23*/	{	3711	,	-27	},
/*24*/	{	3692	,	-26	},
/*25*/	{	3671	,	-25	},
/*26*/	{	3654	,	-24	},
/*27*/	{	3636	,	-23	},
/*28*/	{	3615	,	-22	},
/*29*/	{	3593	,	-21	},
/*30*/	{	3569	,	-20	},
/*31*/	{	3549	,	-19	},
/*32*/	{	3527	,	-18	},
/*33*/	{	3504	,	-17	},
/*34*/	{	3478	,	-16	},
/*35*/	{	3450	,	-15	},
/*36*/	{	3427	,	-14	},
/*37*/	{	3402	,	-13	},
/*38*/	{	3375	,	-12	},
/*39*/	{	3347	,	-11	},
/*40*/	{	3315	,	-10	},
/*41*/	{	3289	,	-9	},
/*42*/	{	3261	,	-8	},
/*43*/	{	3231	,	-7	},
/*44*/	{	3198	,	-6	},
/*45*/	{	3163	,	-5	},
/*46*/	{	3134	,	-4	},
/*47*/	{	3103	,	-3	},
/*48*/	{	3070	,	-2	},
/*49*/	{	3035	,	-1	},
/*50*/	{	2997	,	0	},
/*51*/	{	2966	,	1	},
/*52*/	{	2932	,	2	},
/*53*/	{	2896	,	3	},
/*54*/	{	2858	,	4	},
/*55*/	{	2818	,	5	},
/*56*/	{	2785	,	6	},
/*57*/	{	2749	,	7	},
/*58*/	{	2712	,	8	},
/*59*/	{	2673	,	9	},
/*60*/	{	2631	,	10	},
/*61*/	{	2596	,	11	},
/*62*/	{	2559	,	12	},
/*63*/	{	2520	,	13	},
/*64*/	{	2480	,	14	},
/*65*/	{	2437	,	15	},
/*66*/	{	2401	,	16	},
/*67*/	{	2364	,	17	},
/*68*/	{	2325	,	18	},
/*69*/	{	2284	,	19	},
/*70*/	{	2242	,	20	},
/*71*/	{	2206	,	21	},
/*72*/	{	2169	,	22	},
/*73*/	{	2130	,	23	},
/*74*/	{	2090	,	24	},
/*75*/	{	2048	,	25	},
/*76*/	{	2013	,	26	},
/*77*/	{	1976	,	27	},
/*78*/	{	1939	,	28	},
/*79*/	{	1900	,	29	},
/*80*/	{	1859	,	30	},
/*81*/	{	1825	,	31	},
/*82*/	{	1790	,	32	},
/*83*/	{	1754	,	33	},
/*84*/	{	1717	,	34	},
/*85*/	{	1678	,	35	},
/*86*/	{	1646	,	36	},
/*87*/	{	1613	,	37	},
/*88*/	{	1579	,	38	},
/*89*/	{	1544	,	39	},
/*90*/	{	1508	,	40	},
/*91*/	{	1478	,	41	},
/*92*/	{	1447	,	42	},
/*93*/	{	1415	,	43	},
/*94*/	{	1382	,	44	},
/*95*/	{	1349	,	45	},
/*96*/	{	1321	,	46	},
/*97*/	{	1293	,	47	},
/*98*/	{	1263	,	48	},
/*99*/	{	1234	,	49	},
/*100*/	{	1203	,	50	},
/*101*/	{	1178	,	51	},
/*102*/	{	1151	,	52	},
/*103*/	{	1125	,	53	},
/*104*/	{	1098	,	54	},
/*105*/	{	1070	,	55	},
/*106*/	{	1047	,	56	},
/*107*/	{	1023	,	57	},
/*108*/	{	999	,	58	},
/*109*/	{	975	,	59	},
/*110*/	{	950	,	60	},
/*111*/	{	929	,	61	},
/*112*/	{	908	,	62	},
/*113*/	{	886	,	63	},
/*114*/	{	864	,	64	},
/*115*/	{	842	,	65	},
/*116*/	{	823	,	66	},
/*117*/	{	804	,	67	},
/*118*/	{	785	,	68	},
/*119*/	{	766	,	69	},
/*120*/	{	746	,	70	},
/*121*/	{	730	,	71	},
/*122*/	{	713	,	72	},
/*123*/	{	696	,	73	},
/*124*/	{	678	,	74	},
/*125*/	{	661	,	75	},
/*126*/	{	646	,	76	},
/*127*/	{	631	,	77	},
/*128*/	{	616	,	78	},
/*129*/	{	601	,	79	},
/*130*/	{	586	,	80	},
/*131*/	{	572	,	81	},
/*132*/	{	559	,	82	},
/*133*/	{	546	,	83	},
/*134*/	{	533	,	84	},
/*135*/	{	519	,	85	},
/*136*/	{	507	,	86	},
/*137*/	{	496	,	87	},
/*138*/	{	484	,	88	},
/*139*/	{	472	,	89	},
/*140*/	{	460	,	90	},
/*141*/	{	450	,	91	},
/*142*/	{	440	,	92	},
/*143*/	{	429	,	93	},
/*144*/	{	419	,	94	},
/*145*/	{	409	,	95	},
/*146*/	{	400	,	96	},
/*147*/	{	391	,	97	},
/*148*/	{	382	,	98	},
/*149*/	{	372	,	99	},
/*150*/	{	363	,	100	},
/*151*/	{	355	,	101	},
/*152*/	{	347	,	102	},
/*153*/	{	339	,	103	},
/*154*/	{	331	,	104	},
/*155*/	{	323	,	105	},
/*156*/	{	316	,	106	},
/*157*/	{	309	,	107	},
/*158*/	{	303	,	108	},
/*159*/	{	295	,	109	},
/*160*/	{	288	,	110	}
};
uint8_t array_size_ADC2Temp;
#else //ADC_C_
#define EXTERN extern
EXTERN double temp_sum;
EXTERN double min_temp;
EXTERN double max_temp;
EXTERN double avg_temp;
EXTERN uint8_t temp_max_num;
EXTERN uint8_t temp_min_num;

EXTERN uint32_t adc_val2[3];
EXTERN uint32_t adc_curr_init_val;
EXTERN double adc_voltage_val;
EXTERN double adc_Hcurrent_init_val;
EXTERN double adc_Hcurrent_val_temp;
EXTERN double adc_Hcurrent_val;
EXTERN uint32_t multiplexer_setting_gpio[10];
EXTERN int16_t swADC2Temp[][2];
EXTERN uint8_t array_size_ADC2Temp;
#endif //ADC_C_

/* USER CODE END Includes */

extern ADC_HandleTypeDef hadc2;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_ADC2_Init(void);

/* USER CODE BEGIN Prototypes */
int8_t binary_search(uint16_t adc_value, uint8_t array_size);
void Current_offset(void);
void get_volt_curr_adc(void);


void relay_on(void);
void relay_off(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

