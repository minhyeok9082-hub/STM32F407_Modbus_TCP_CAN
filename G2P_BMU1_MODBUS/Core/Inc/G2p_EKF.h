/*
 * File: G2p_EKF.h
 *
 * Code generated for Simulink model :G2p_EKF.
 *
 * Model version      : 1.8
 * Simulink Coder version    : 9.2 (R2019b) 18-Jul-2019
 * TLC version       : 9.2 (Aug 22 2019)
 * C/C++ source code generated on  : Tue Jul  1 14:48:21 2025
 *
 * Target selection: stm32.tlc
 * Embedded hardware selection: STMicroelectronics->STM32 32-bit Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 *
 *
 *
 * ******************************************************************************
 * * attention
 * *
 * * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
 * * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
 * * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
 * * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
 * * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
 * * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
 * *
 * ******************************************************************************
 */

#ifndef RTW_HEADER_G2p_EKF_h_
#define RTW_HEADER_G2p_EKF_h_
#include <math.h>
#include <string.h>
#include <stddef.h>
#include "STM32_Config.h"
/*#include "G2p_EKF_External_Functions.h"
 *
 */
#ifndef G2p_EKF_COMMON_INCLUDES_
# define G2p_EKF_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* G2p_EKF_COMMON_INCLUDES_ */

#include "G2p_EKF_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
# define rtmGetErrorStatus(rtm)        ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
# define rtmSetErrorStatus(rtm, val)   ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T Delay_DSTATE;                 /* '<S1>/Delay' */
  real_T UnitDelay1_DSTATE;            /* '<S1>/Unit Delay1' */
  real_T Delay_DSTATE_j[10];           /* '<S2>/Delay' */
  real_T Delay1_DSTATE[10];            /* '<S2>/Delay1' */
  real_T Delay2_DSTATE;                /* '<S2>/Delay2' */
  real_T Delay3_DSTATE[4];             /* '<S2>/Delay3' */
  real_T buf[10];                      /* '<S2>/MATLAB Function4' */
  real_T n;                            /* '<S2>/MATLAB Function4' */
  real_T buffull;                      /* '<S2>/MATLAB Function4' */
  real_T buf_c[10];                    /* '<S2>/MATLAB Function3' */
  real_T n_c;                          /* '<S2>/MATLAB Function3' */
  real_T buffull_p;                    /* '<S2>/MATLAB Function3' */
  real_T buf_h[10];                    /* '<S2>/MATLAB Function2' */
  real_T n_g;                          /* '<S2>/MATLAB Function2' */
  real_T buffull_o;                    /* '<S2>/MATLAB Function2' */
  uint8_T icLoad;                      /* '<S1>/Delay' */
} DW_G2p_EKF;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: [10,25,45]
   * Referenced by: '<S5>/Constant'
   */
  real_T Constant_Value[3];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S3>/SOC_Cd table'
   *   '<S3>/SOC_OCV table'
   *   '<S3>/SOC_Rd table'
   *   '<S3>/SOC_Ri table'
   *   '<S5>/SOC_OCV table_10'
   *   '<S5>/SOC_OCV table_25'
   *   '<S5>/SOC_OCV table_45'
   */
  real_T pooled3[21];

  /* Expression: SOC_OCVtable(:,1)*7
   * Referenced by: '<S5>/SOC_OCV table_10'
   */
  real_T SOC_OCVtable_10_bp01Data[21];

  /* Expression: SOC_OCVtable(:,2)*7
   * Referenced by: '<S5>/SOC_OCV table_25'
   */
  real_T SOC_OCVtable_25_bp01Data[21];

  /* Expression: SOC_OCVtable(:,3)*7
   * Referenced by: '<S5>/SOC_OCV table_45'
   */
  real_T SOC_OCVtable_45_bp01Data[21];

  /* Expression: [231, 244.2, 251.4]
   * Referenced by: '<Root>/Temp_Capacity table1'
   */
  real_T Temp_Capacitytable1_tableData[3];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<Root>/Temp_Capacity table1'
   *   '<S3>/SOC_Cd table'
   *   '<S3>/SOC_OCV table'
   *   '<S3>/SOC_Rd table'
   *   '<S3>/SOC_Ri table'
   */
  real_T pooled4[3];

  /* Expression: SOC_OCVtable
   * Referenced by: '<S3>/SOC_OCV table'
   */
  real_T SOC_OCVtable_tableData[63];

  /* Expression: rdiff
   * Referenced by: '<S3>/SOC_Rd table'
   */
  real_T SOC_Rdtable_tableData[63];

  /* Expression: cdiff
   * Referenced by: '<S3>/SOC_Cd table'
   */
  real_T SOC_Cdtable_tableData[63];

  /* Expression: ri
   * Referenced by: '<S3>/SOC_Ri table'
   */
  real_T SOC_Ritable_tableData[63];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S3>/SOC_Cd table'
   *   '<S3>/SOC_OCV table'
   *   '<S3>/SOC_Rd table'
   *   '<S3>/SOC_Ri table'
   */
  uint32_T pooled7[2];
} ConstP_G2p_EKF;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T Voltage;                      /* '<Root>/Voltage' */
  real_T Current;                      /* '<Root>/Current' */
  real_T Temperature;                  /* '<Root>/Temperature' */
} ExtU_G2p_EKF;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T SOC;                          /* '<Root>/SOC' */
  real_T ModelVoltage;                 /* '<Root>/V_estimation' */
} ExtY_G2p_EKF;

/* Real-time Model Data Structure */
struct tag_RTM_G2p_EKF {
  const char_T *errorStatus;
};

/* Block states (default storage) */
extern DW_G2p_EKF G2p_EKF_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_G2p_EKF G2p_EKF_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_G2p_EKF G2p_EKF_Y;

/* Constant parameters (default storage) */
extern const ConstP_G2p_EKF G2p_EKF_ConstP;

/* Model entry point functions */
extern void G2p_EKF_initialize(void);
extern void G2p_EKF_step(void);

/* Real-time Model object */
extern RT_MODEL_G2p_EKF *const G2p_EKF_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S2>/Reshape' : Reshape block reduction
 * Block '<Root>/Reshape' : Reshape block reduction
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'G2p_EKF'
 * '<S1>'   : 'G2p_EKF/F(Xk)'
 * '<S2>'   : 'G2p_EKF/Kalman gain'
 * '<S3>'   : 'G2p_EKF/Parameter estimation'
 * '<S4>'   : 'G2p_EKF/Y(Xk)'
 * '<S5>'   : 'G2p_EKF/F(Xk)/Parameter estimation'
 * '<S6>'   : 'G2p_EKF/F(Xk)/Parameter estimation2'
 * '<S7>'   : 'G2p_EKF/Kalman gain/MATLAB Function'
 * '<S8>'   : 'G2p_EKF/Kalman gain/MATLAB Function1'
 * '<S9>'   : 'G2p_EKF/Kalman gain/MATLAB Function2'
 * '<S10>'  : 'G2p_EKF/Kalman gain/MATLAB Function3'
 * '<S11>'  : 'G2p_EKF/Kalman gain/MATLAB Function4'
 */
#endif                                 /* RTW_HEADER_G2p_EKF_h_ */

/* File trailer for Real-Time Workshop generated code.
 *
 * [EOF] G2p_EKF.h
 */
