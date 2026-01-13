/*
 * debug.h
 *
 *  Created on: Nov 27, 2023
 *      Author: SH Chae
 */

#ifndef INC_DEBUG_H_
#define INC_DEBUG_H_

// 매핑 함수 구조체
typedef struct {
    char name[50];
    void (*function_ptr)();
    uint8_t num_params;
} FunctionMapping;

#undef EXTERN
#ifdef DEBUG_C_
#define EXTERN
#else //DEBUG_C_
#define EXTERN extern
#endif //DEBUG_C_

#define C_NUM_MAPPING_FUNCTION	20

EXTERN FunctionMapping mapping[C_NUM_MAPPING_FUNCTION];
EXTERN uint8_t can_dbg_flag;
EXTERN uint8_t can_err_dbg_flag;

EXTERN void sendBufferViaUART(void);
EXTERN void Debug_Init(void);
EXTERN void Help_Function(void);
EXTERN void CAN_Debug_OnOff(uint16_t);
EXTERN void Set_Bal_Target_Volt(uint16_t uw_target_volt);

EXTERN void MappingFunctionAdd(FunctionMapping *mapping, char *name, void (*function_ptr)(), uint8_t num_params);
EXTERN uint8_t CallMappedFunction(FunctionMapping *mapping, char *name, uint8_t *params);



#endif /* INC_DEBUG_H_ */
