/*
 * can.c
 *
 *  Created on: Dec 11, 2023
 *      Author: User
 */

#define CAN_PROTOCOL_C_

#include "main.h"
#include "adc.h"
#include "task.h"
#include "queue.h"
#include "debug.h"
#include "G2p_EKF.h"
#include "can_protocol.h"
#include "modbus_tcp.h"

#define SubID0		0
#define SubID1		1
#define SubID2		2
#define SubID3		3
#define SubID4		4
#define SubID5		5
#define SubID6		6
#define SubID7		7
#define SubID8		8
#define SubID9		9

// [★] BMU1 RACK1 VOLTAGE ID
#define SubID10		10
#define SubID11		11
#define SubID12		12
#define SubID13		13
#define SubID14		14
#define SubID15		15
#define SubID16		16
#define SubID17		17
#define SubID18		18
#define SubID19		19
#define SubID20		20
#define SubID21		21
#define SubID22		22
#define SubID23		23
#define SubID24		24
#define SubID25		25
#define SubID26		26
#define SubID27		27
#define SubID28		28
#define SubID29		29
#define SubID30		30
#define SubID31		31
#define SubID32		32
#define SubID33		33
#define SubID34		34
#define SubID35		35
#define SubID36		36
#define SubID37		37
#define SubID38		38
// [★] BMU1 RACK2 VOLTAGE ID
#define SubID39		39
#define SubID40		40
#define SubID41		41
#define SubID42		42
#define SubID43		43
#define SubID44		44
#define SubID45		45
#define SubID46		46
#define SubID47		47
#define SubID48		48
#define SubID49		49
#define SubID50		50
#define SubID51		51
#define SubID52		52
#define SubID53     53
#define SubID54     54
#define SubID55     55
#define SubID56     56
#define SubID57     57
#define SubID58     58
#define SubID59     59
#define SubID60     60
#define SubID61     61
#define SubID62     62
#define SubID63     63
#define SubID64     64
#define SubID65     65
#define SubID66     66
#define SubID67     67
// [★] BMU1 TEMP1 ID
#define SubID68     68
#define SubID69     69
#define SubID70     70
#define SubID71     71
#define SubID72     72
#define SubID73     73
#define SubID74     74
#define SubID75     75
#define SubID76     76
#define SubID77     77
#define SubID78     78
#define SubID79     79
#define SubID80     80
#define SubID81     81
#define SubID82     82
// [★] BMU1 TEMP2 ID
#define SubID83     83
#define SubID84     84
#define SubID85     85
#define SubID86     86
#define SubID87     87
#define SubID88     88
#define SubID89     89
#define SubID90     90
#define SubID91     91
#define SubID92     92
#define SubID93     93
#define SubID94     94
#define SubID95     95
#define SubID96     96
#define SubID97     97


#define REQUEST_100ms 0x310
#define REQUEST_1s 0x320
#define REQUEST_all 0x340

#define REQUEST_BMU2_DATA  0x360

void CAN_Request_BMU2_Data(void)
{
    can2TxHeader.StdId = REQUEST_BMU2_DATA;
    can2TxHeader.RTR   = CAN_RTR_DATA;
    can2TxHeader.IDE   = CAN_ID_STD;
    can2TxHeader.DLC   = 1;
    can2Tx0Data[0] = (can_index >> 0);


    uint32_t mailbox;
    while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0) {}
    HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &mailbox);
}


void initial_can_address(void)
{
	//[1] CAN 주소 오프셋 초기화
	//DIP 스위치로부터 계산된 값이 들어갈 변수
	INITIAL_CAN2_ADDRESS = 0;

	//[2] DIP 스위치 상태를 임시 저장할 배열 (?)
	// DIP_SW_CHANNEL 개수만큼 비트값 저장 (?)
	char address_temp[DIP_SW_CHANNEL];

	//[3] DIP 스위치 입력 READ
	// i=0 -> DIP1, i=1 -> DIP2
	// HAL_GPIO_Readpin 결과 : 0 or 1
	for(uint8_t i = 0; i < 2; i++)
	{
		address_temp[i] = HAL_GPIO_ReadPin(DIP_GPIO_Port, (DIP1_Pin<<i));
	}

	//[4] DIP 스위치 비트 조합
	//address_temp[0] -> bit0
	//address_temp[1] -> bit1
	// 결과 : INITIAL_CAN2_ADDRESS = DIP2 * 2 + DIP1 *1
	for(uint8_t j = 0; j < DIP_SW_CHANNEL; j++)
	{
		INITIAL_CAN2_ADDRESS |= (address_temp[j] << j);
	}

	//[5] 계산된 DIP 오프셋을 모든 CAN ID에 더함 (?)
	// 노드별 CAN ID 충돌 방지를 위한 주소 이동 (?)
	for(uint8_t i=0; i < CAN_ADDRESS_CHANNEL ; i++)
	{
		can_address[i] += INITIAL_CAN2_ADDRESS;
	}
	for(uint8_t i=0; i < BMU1_VOL1_ADDRESS_CHANNEL ; i++)
	{
		CAN_BMU1_Rack1_Voltage_All_address[i] += INITIAL_CAN2_ADDRESS;
	}
	for(uint8_t i=0; i < BMU1_VOL2_ADDRESS_CHANNEL ; i++)
	{
		CAN_BMU1_Rack2_Voltage_All_address[i] += INITIAL_CAN2_ADDRESS;
	}
	for(uint8_t i=0; i < BMU1_TEMP1_ADDRESS_CHANNEL ; i++)
	{
		CAN_BMU1_Rack1_Temp_All_address[i] += INITIAL_CAN2_ADDRESS;
	}
	for(uint8_t i=0; i < BMU1_TEMP2_ADDRESS_CHANNEL ; i++)
	{
		CAN_BMU1_Rack2_Temp_All_address[i] += INITIAL_CAN2_ADDRESS;
	}
}


void can_100ms_trans(void)
{
	//[1] 송신 CAN ID 설정
	// SubID0에 해당하는 CAN ID를 사용 (Value : 1024, 0x400)
	can2TxHeader.StdId = can_address[SubID0];

	//[2] 데이터 프레임 설정
	can2TxHeader.RTR = CAN_RTR_DATA;

	//[3] Standard ID(11bit) 사용
	can2TxHeader.IDE = CAN_ID_STD;

	//[4] 데이터 길이 = 8byte.
	can2TxHeader.DLC = 8;

	//[5] Byte 0 : index
	can2Tx0Data[0] = (can_index >> 0);

	//[6] Byte 1~2 : 전체 셀 전압 합(상위 / 하위 바이트)
	can2Tx0Data[1] = (uint8_t)((cell_sum & 0xFF00) >> 8);
	can2Tx0Data[2] = (uint8_t)((cell_sum & 0x00FF) >> 0);

	//[7] Byte 3~4 : 최대 셀 전압 (상위 / 하위 바이트)
	can2Tx0Data[3] = (uint8_t)((max_vol & 0xFF00) >> 8);
	can2Tx0Data[4] = (uint8_t)((max_vol & 0x00FF) >> 0);

	//[8] Byte 5~6 : 최소 셀 전압 (상위 / 하위 바이트)
	can2Tx0Data[5] = (uint8_t)((min_vol & 0xFF00) >> 8);
	can2Tx0Data[6] = (uint8_t)((min_vol & 0x00FF) >> 0);

	//[9] Byte 7 : fault 상태 정보
	can2Tx0Data[7] = Fault_Info;

	//[10] 사용 가능한 TX Mailbox 개수 확인
	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);

	//[11] CAN TX Mailbox에 메시지 적재
	//성공할 때까지 대기
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
	//[12] 다음 프레임을 위한 인덱스 갱신
	can_index_cal();
}

void _1s_function(void)
{

	check_ltc_timer();

	//can_address[SubID1]
	can_1s_trans_data();

	//can_1s_trans_bal();
}




void CAN_BMU1_Rack1_Voltage_All(void)
{
	can2TxHeader.RTR = CAN_RTR_DATA;
    can2TxHeader.IDE = CAN_ID_STD;
    for(uint8_t subId = SubID10; subId <= SubID38; subId++)
    {
       can2TxHeader.StdId = CAN_BMU1_Rack1_Voltage_All_address[subId - SubID10];
       if ((subId % 2)==0)
       {
            can2TxHeader.DLC = 8;
            can2Tx0Data[0] = (uint8_t)((5000 & 0x00FF));
            can2Tx0Data[1] = (uint8_t)((5000 & 0xFF00) >> 8);
            can2Tx0Data[2] = (uint8_t)((3801 & 0x00FF));
            can2Tx0Data[3] = (uint8_t)((3801 & 0xFF00) >> 8);
            can2Tx0Data[4] = (uint8_t)((3802 & 0x00FF));
            can2Tx0Data[5] = (uint8_t)((3802 & 0xFF00) >> 8);
            can2Tx0Data[6] = (uint8_t)((5003 & 0x00FF));
            can2Tx0Data[7] = (uint8_t)((5003 & 0xFF00) >> 8);
            if (subId == SubID10)
            {
              uint16_t reg0 = (uint16_t)((can2Tx0Data[1] << 8) | can2Tx0Data[0]);
              can_0x405_val0 = reg0;
            }
        }
       else
       {
    	    can2TxHeader.DLC = 6;
    	    can2Tx0Data[0] = (uint8_t)((3900 & 0x00FF));
    	    can2Tx0Data[1] = (uint8_t)((3900 & 0xFF00) >> 8);
            can2Tx0Data[2] = (uint8_t)((7001 & 0x00FF));
            can2Tx0Data[3] = (uint8_t)((7001 & 0xFF00) >> 8);
            can2Tx0Data[4] = (uint8_t)((3902 & 0x00FF));
            can2Tx0Data[5] = (uint8_t)((3902 & 0xFF00) >> 8);
        }
       modbus_update_from_can((uint16_t)can2TxHeader.StdId, can2Tx0Data, can2TxHeader.DLC);
       uint32_t mailbox;
       while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0) {}
          HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &mailbox);
    }
}

    void CAN_BMU1_Rack2_Voltage_All(void)
{
	can2TxHeader.RTR = CAN_RTR_DATA;
    can2TxHeader.IDE = CAN_ID_STD;
    for(uint8_t subId = SubID39; subId <= SubID67; subId++)
    {
       can2TxHeader.StdId = CAN_BMU1_Rack2_Voltage_All_address[subId - SubID39];
       if ((subId % 2)==0)
       {
    	   can2TxHeader.DLC = 6;
    	   can2Tx0Data[0] = (uint8_t)((4100 & 0x00FF));
    	   can2Tx0Data[1] = (uint8_t)((4100 & 0xFF00) >> 8);
    	   can2Tx0Data[2] = (uint8_t)((4101 & 0x00FF));
    	   can2Tx0Data[3] = (uint8_t)((4101 & 0xFF00) >> 8);
    	   can2Tx0Data[4] = (uint8_t)((4102 & 0x00FF));
    	   can2Tx0Data[5] = (uint8_t)((4102 & 0xFF00) >> 8);

        }
       else
       {
    	   can2TxHeader.DLC = 8;
    	   can2Tx0Data[0] = (uint8_t)((4000 & 0x00FF));
    	   can2Tx0Data[1] = (uint8_t)((4000 & 0xFF00) >> 8);
    	   can2Tx0Data[2] = (uint8_t)((4001 & 0x00FF));
    	   can2Tx0Data[3] = (uint8_t)((4001 & 0xFF00) >> 8);
    	   can2Tx0Data[4] = (uint8_t)((4002 & 0x00FF));
    	   can2Tx0Data[5] = (uint8_t)((4002 & 0xFF00) >> 8);
    	   can2Tx0Data[6] = (uint8_t)((4003 & 0x00FF));
    	   can2Tx0Data[7] = (uint8_t)((4003 & 0xFF00) >> 8);
        }
       modbus_update_from_can((uint16_t)can2TxHeader.StdId, can2Tx0Data, can2TxHeader.DLC);
       uint32_t mailbox;
       while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0) {}
          HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &mailbox);
    }
}
    void CAN_BMU1_Rack1_Temp_All(void)
{
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;

	for(uint8_t subId = SubID68; subId <= SubID82; subId++)
	    {
	       can2TxHeader.StdId = CAN_BMU1_Rack1_Temp_All_address[subId - SubID68];
	       can2TxHeader.DLC = 8;

	       can2Tx0Data[0] = (uint8_t)((2555 & 0x00FF));
	       can2Tx0Data[1] = (uint8_t)((2555 & 0xFF00) >> 8);

	       can2Tx0Data[2] = (uint8_t)((2655 & 0x00FF));
	       can2Tx0Data[3] = (uint8_t)((2655 & 0xFF00) >> 8);

	       can2Tx0Data[4] = (uint8_t)((2755 & 0x00FF));
	       can2Tx0Data[5] = (uint8_t)((2755 & 0xFF00) >> 8);

	       can2Tx0Data[6] = (uint8_t)((2855 & 0x00FF));
	       can2Tx0Data[7] = (uint8_t)((2855 & 0xFF00) >> 8);

      modbus_update_from_can((uint16_t)can2TxHeader.StdId, can2Tx0Data, can2TxHeader.DLC);
      uint32_t mailbox;
       while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0) {}
       HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &mailbox);
	    }
}

void CAN_BMU1_Rack2_Temp_All(void)
{
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;

	for(uint8_t subId = SubID83; subId <= SubID97; subId++)
	    {
	       can2TxHeader.StdId = CAN_BMU1_Rack2_Temp_All_address[subId - SubID83];
	       can2TxHeader.DLC = 8;

	       can2Tx0Data[0] = (uint8_t)((2599 & 0x00FF));
	       can2Tx0Data[1] = (uint8_t)((2599 & 0xFF00) >> 8);

	       can2Tx0Data[2] = (uint8_t)((2699 & 0x00FF));
	       can2Tx0Data[3] = (uint8_t)((2699 & 0xFF00) >> 8);

	       can2Tx0Data[4] = (uint8_t)((2799 & 0x00FF));
	       can2Tx0Data[5] = (uint8_t)((2799 & 0xFF00) >> 8);

	       can2Tx0Data[6] = (uint8_t)((2899 & 0x00FF));
	       can2Tx0Data[7] = (uint8_t)((2899 & 0xFF00) >> 8);

	      modbus_update_from_can((uint16_t)can2TxHeader.StdId, can2Tx0Data, can2TxHeader.DLC);
	      uint32_t mailbox;
	       while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0) {}
	       HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &mailbox);
	    }
 }

void can_1s_trans_data(void)
{
	//[1] can_address[1] = 1025, 0x401
	can2TxHeader.StdId = can_address[SubID1];

	can2TxHeader.RTR = CAN_RTR_DATA;

	can2TxHeader.IDE = CAN_ID_STD;

	can2TxHeader.DLC = 8;

	can2Tx0Data[0] = (can_index >> 0);
	//[2] Byte 1 : 평균 온도
	//음수 / 양수 모두 표현 가능하도록 signed 처리
	if(avg_temp<0)
		can2Tx0Data[1] = (int8_t)avg_temp;
	else
		can2Tx0Data[1] = (uint8_t)avg_temp;
	//[3] Byte 2 : 최대 온도
	if(max_temp<0)
		can2Tx0Data[2] = (int8_t)max_temp;
	else
		can2Tx0Data[2] = (uint8_t)max_temp;

	//[4] Byte 3 : 최소 온도
	if(min_temp<0)
		can2Tx0Data[3] = (int8_t)min_temp;
	else
		can2Tx0Data[3] = (uint8_t)min_temp;
	// Byte 4~5 : ADC 측정 전압 값
	// 16bit 데이터를 상위 / 하위 바이트로 분리
	can2Tx0Data[4] = (uint8_t)(((uint16_t)adc_voltage_val & 0xFF00) >> 8);
	can2Tx0Data[5] = (uint8_t)(((uint16_t)adc_voltage_val & 0x00FF) >> 0);

	// Byte 6~7 : 평균 셀 전압
	// 16bit 데이터를 상위 / 하위 바이트로 분리
	can2Tx0Data[6] = (uint8_t)((avg_vol & 0xFF00) >> 8);
	can2Tx0Data[7] = (uint8_t)((avg_vol & 0x00FF) >> 0);

//	printf("%d %d %d %d %d\r\n", (int)avg_temp, (int)max_temp, (int)min_temp, (int)adc_voltage_val, (int)avg_vol);
	if(can_dbg_flag == ON)
	{
//		printf("TX:%x %x %x %x ",can2Tx0Data[0],can2Tx0Data[1],can2Tx0Data[2],can2Tx0Data[3]);
//		printf("%x %x %x %x\r\n",can2Tx0Data[4],can2Tx0Data[5],can2Tx0Data[6],can2Tx0Data[7]);
	}

	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
	can_index_cal();
}

void can_1s_trans_bal(void)
{
	//S Pin Status
	can2TxHeader.StdId = can_address[SubID3]; //1027
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;
	can2TxHeader.DLC = 8;
	can2Tx0Data[0] = (can_index >> 0);
	can2Tx0Data[1] = BMS_BAL_STATUS[0];
	can2Tx0Data[2] = BMS_BAL_STATUS[1];
	can2Tx0Data[3] = (BMS_BAL_STATUS[2]&0x0f);
	can2Tx0Data[4] = vol_max_num;
	can2Tx0Data[5] = vol_min_num;
	can2Tx0Data[6] = temp_max_num;
    can2Tx0Data[7] = temp_min_num;

	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
	can_index_cal();
}

// Response for all request
uint8_t CAN_G2P_Address[5] = {0x06,0x07,0x08,};

void can_response_request(void)
{
    CAN_BMU1_Rack1_Voltage_All();
    CAN_BMU1_Rack2_Voltage_All();
    CAN_BMU1_Rack1_Temp_All();
    CAN_BMU1_Rack2_Temp_All();
}

/*{
#ifdef D_CAN_DEBUG
	if(can_dbg_flag == ON)
	{
		printf("@V ");
		for(uint8_t i = 0; i < 2; i++)
		{
			for(uint8_t j = 0; j < 10; j++)
			{
				printf("%d ",buf_var[i].volt[j]);
			}
//			printf("\r\n");
		}
		printf("\r\n");
	}
#endif // D_CAN_DEBUG

	 Send all battery voltage
	can2TxHeader.StdId = CAN_G2P_Address[0];
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;
	can2TxHeader.DLC = 8;
	can2Tx0Data[0] = (uint8_t)((buf_var[0].volt[0] & 0x00FF) >> 0);
	can2Tx0Data[1] = (uint8_t)((buf_var[0].volt[0] & 0xFF00) >> 8);
	can2Tx0Data[2] = (uint8_t)((buf_var[0].volt[1] & 0x00FF) >> 0);
	can2Tx0Data[3] = (uint8_t)((buf_var[0].volt[1] & 0xFF00) >> 8);
	can2Tx0Data[4] = (uint8_t)((buf_var[0].volt[2] & 0x00FF) >> 0);
	can2Tx0Data[5] = (uint8_t)((buf_var[0].volt[2] & 0xFF00) >> 8);
	can2Tx0Data[6] = (uint8_t)((buf_var[0].volt[3] & 0x00FF) >> 0);
	can2Tx0Data[7] = (uint8_t)((buf_var[0].volt[3] & 0xFF00) >> 8);
	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
	can2TxHeader.StdId = CAN_G2P_Address[1];
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;
	can2TxHeader.DLC = 6;
	can2Tx0Data[0] = (uint8_t)((buf_var[0].volt[4] & 0x00FF) >> 0);
	can2Tx0Data[1] = (uint8_t)((buf_var[0].volt[4] & 0xFF00) >> 8);
	can2Tx0Data[2] = (uint8_t)((buf_var[0].volt[5] & 0x00FF) >> 0);
	can2Tx0Data[3] = (uint8_t)((buf_var[0].volt[5] & 0xFF00) >> 8);
	can2Tx0Data[4] = (uint8_t)((buf_var[0].volt[6] & 0x00FF) >> 0);
	can2Tx0Data[5] = (uint8_t)((buf_var[0].volt[6] & 0xFF00) >> 8);
	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
	can2TxHeader.StdId = CAN_G2P_Address[2];
	can2TxHeader.RTR = CAN_RTR_DATA;
	can2TxHeader.IDE = CAN_ID_STD;
	can2TxHeader.DLC = 7;
	for(uint8_t i = 0; i < 4; i++)
	{
		if(buf_var[0].temp[i] < 0)
		{
			can2Tx0Data[i] = (int8_t)buf_var[0].temp[i];
		}
		else
		{
			can2Tx0Data[i] = (uint8_t)buf_var[0].temp[i];
		}
	}
	if(adc_Hcurrent_val<0)
	{
		can2Tx0Data[4] = (int8_t)((((int16_t)(adc_Hcurrent_val*100)) & 0x00FF) >> 0);
		can2Tx0Data[5] = (int8_t)((((int16_t)(adc_Hcurrent_val*100)) & 0xFF00) >> 8);
	}
	else
	{
		can2Tx0Data[4] = (uint8_t)((((int16_t)(adc_Hcurrent_val*100)) & 0x00FF) >> 0);
		can2Tx0Data[5] = (uint8_t)((((int16_t)(adc_Hcurrent_val*100)) & 0xFF00) >> 8);
	}
	can2Tx0Data[6] = (uint8_t)(G2p_EKF_Y.SOC*100);
	TxMailBox = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
	while(HAL_CAN_AddTxMessage(&hcan2, &can2TxHeader, can2Tx0Data, &TxMailBox) != HAL_OK)
	{
	}
}*/


void can_response(void)
{
	// [1] 방금 수신된 CAN 프레임의 ID와 DLC를 저장
	CAN_RX_ADDRESS = can2RxHeader.StdId;
	CAN_RX_LEN = can2RxHeader.DLC;

	// [2] 100ms 데이터 요청
	if (CAN_RX_ADDRESS == REQUEST_100ms)
	{
		enqueue(&Q, CAN_TX_STATE_100ms);
	}

	// [3] 1s 데이터 요청 (★ 여기에 BMU2 1s 요청 추가)
	else if (CAN_RX_ADDRESS == REQUEST_1s)//0x320
	{

		enqueue(&Q, CAN_TX_STATE_1s);
		CAN_Request_BMU2_Data();


		BMS_STATUS = can2Rx0Data[1];
		if (BMS_STATUS)
			enqueue(&Q, STOP_BALANCING);

	}

	// [4] ALL 데이터 요청 (기존 그대로 유지)
	else if (CAN_RX_ADDRESS == REQUEST_all)//0x340
	{
		if (INITIAL_CAN2_ADDRESS == can2Rx0Data[0])
		{
			enqueue(&Q, CAN_TX_STATE_ALL);

		}
	}

	if (CAN_RX_ADDRESS >= 0x500 && CAN_RX_ADDRESS <= 0x529)
	{
		modbus_update_from_can((uint16_t)CAN_RX_ADDRESS, can2Rx0Data, CAN_RX_LEN);
	}
}




void can_index_cal(void)
{
	if(can_index == 0xff)
		can_index = 0;
	else
		can_index++;
}
