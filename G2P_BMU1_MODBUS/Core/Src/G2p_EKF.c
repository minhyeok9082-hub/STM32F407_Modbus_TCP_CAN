/*
 * File: G2p_EKF.c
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

#include "G2p_EKF.h"
#include "G2p_EKF_private.h"

/* Block states (default storage) */
DW_G2p_EKF G2p_EKF_DW;

/* External inputs (root inport signals with default storage) */
ExtU_G2p_EKF G2p_EKF_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_G2p_EKF G2p_EKF_Y;

/* Real-time model */
RT_MODEL_G2p_EKF G2p_EKF_M_;
RT_MODEL_G2p_EKF *const G2p_EKF_M = &G2p_EKF_M_;

/* Lookup Binary Search Utility BINARYSEARCH_real_T */
void BINARYSEARCH_real_T(uint32_T *piLeft, uint32_T *piRght, real_T u, const
  real_T *pData, uint32_T iHi)
{
  /* Find the location of current input value in the data table. */
  *piLeft = 0U;
  *piRght = iHi;
  if (u <= pData[0] ) {
    /* Less than or equal to the smallest point in the table. */
    *piRght = 0U;
  } else if (u >= pData[iHi] ) {
    /* Greater than or equal to the largest point in the table. */
    *piLeft = iHi;
  } else {
    uint32_T i;

    /* Do a binary search. */
    while (( *piRght - *piLeft ) > 1U ) {
      /* Get the average of the left and right indices using to Floor rounding. */
      i = (*piLeft + *piRght) >> 1;

      /* Move either the right index or the left index so that */
      /*  LeftDataPoint <= CurrentValue < RightDataPoint */
      if (u < pData[i] ) {
        *piRght = i;
      } else {
        *piLeft = i;
      }
    }
  }
}

/* Lookup Utility LookUp_real_T_real_T */
void LookUp_real_T_real_T(real_T *pY, const real_T *pYData, real_T u, const
  real_T *pUData, uint32_T iHi)
{
  uint32_T iLeft;
  uint32_T iRght;
  BINARYSEARCH_real_T( &(iLeft), &(iRght), u, pUData, iHi);

  {
    real_T lambda;
    if (pUData[iRght] > pUData[iLeft] ) {
      real_T num;
      real_T den;
      den = pUData[iRght];
      den -= pUData[iLeft];
      num = u;
      num -= pUData[iLeft];
      lambda = num / den;
    } else {
      lambda = 0.0;
    }

    {
      real_T yLeftCast;
      real_T yRghtCast;
      yLeftCast = pYData[iLeft];
      yRghtCast = pYData[iRght];
      yLeftCast += lambda * ( yRghtCast - yLeftCast );
      (*pY) = yLeftCast;
    }
  }
}

real_T look1_binlxpw(real_T u0, const real_T bp0[], const real_T table[],
                     uint32_T maxIndex)
{
  real_T frac;
  uint32_T iRght;
  uint32_T iLeft;
  uint32_T bpIdx;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Linear'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Linear'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = (u0 - bp0[0U]) / (bp0[1U] - bp0[0U]);
  } else if (u0 < bp0[maxIndex]) {
    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex - 1U;
    frac = (u0 - bp0[maxIndex - 1U]) / (bp0[maxIndex] - bp0[maxIndex - 1U]);
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'portable wrapping'
   */
  return (table[iLeft + 1U] - table[iLeft]) * frac + table[iLeft];
}

real_T look2_binlxpw(real_T u0, real_T u1, const real_T bp0[], const real_T bp1[],
                     const real_T table[], const uint32_T maxIndex[], uint32_T
                     stride)
{
  real_T frac;
  uint32_T bpIndices[2];
  real_T fractions[2];
  real_T yL_1d;
  uint32_T iRght;
  uint32_T bpIdx;
  uint32_T iLeft;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Linear'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Linear'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = (u0 - bp0[0U]) / (bp0[1U] - bp0[0U]);
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search */
    bpIdx = maxIndex[0U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[0U];
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u0 - bp0[iLeft]) / (bp0[iLeft + 1U] - bp0[iLeft]);
  } else {
    iLeft = maxIndex[0U] - 1U;
    frac = (u0 - bp0[maxIndex[0U] - 1U]) / (bp0[maxIndex[0U]] - bp0[maxIndex[0U]
      - 1U]);
  }

  fractions[0U] = frac;
  bpIndices[0U] = iLeft;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Linear'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u1 <= bp1[0U]) {
    iLeft = 0U;
    frac = (u1 - bp1[0U]) / (bp1[1U] - bp1[0U]);
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search */
    bpIdx = maxIndex[1U] >> 1U;
    iLeft = 0U;
    iRght = maxIndex[1U];
    while (iRght - iLeft > 1U) {
      if (u1 < bp1[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    frac = (u1 - bp1[iLeft]) / (bp1[iLeft + 1U] - bp1[iLeft]);
  } else {
    iLeft = maxIndex[1U] - 1U;
    frac = (u1 - bp1[maxIndex[1U] - 1U]) / (bp1[maxIndex[1U]] - bp1[maxIndex[1U]
      - 1U]);
  }

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'portable wrapping'
   */
  bpIdx = iLeft * stride + bpIndices[0U];
  yL_1d = (table[bpIdx + 1U] - table[bpIdx]) * fractions[0U] + table[bpIdx];
  bpIdx += stride;
  return (((table[bpIdx + 1U] - table[bpIdx]) * fractions[0U] + table[bpIdx]) -
          yL_1d) * frac + yL_1d;
}

/* Model step function */
void G2p_EKF_step(void)
{
  /* local block i/o variables */
  real_T rtb_LookupTableDynamic;
  int32_T k;
  real_T A[4];
  real_T Pp[4];
  real_T rtb_Sum_j;
  real_T rtb_Divide6;
  real_T rtb_Sum1_g;
  real_T rtb_Product2;
  real_T rtb_Sum;
  real_T rtb_Sum_b;
  real_T rtb_Sum5;
  real_T rtb_TmpSignalConversionAtLookupTableDynamicInport3[3];
  real_T A_0[4];
  real_T K_idx_0;
  int32_T Delay3_DSTATE_tmp;
  int32_T Delay3_DSTATE_tmp_0;
  static const real_T Q[4] = { 1.0E-10, 0.0, 0.0, 0.1 };

  /* S-Function Block: <Root>/STM32_Config */
  rtb_TmpSignalConversionAtLookupTableDynamicInport3[0] = look1_binlxpw
    (G2p_EKF_U.Voltage, G2p_EKF_ConstP.SOC_OCVtable_10_bp01Data,
     G2p_EKF_ConstP.pooled3, 20U);
  rtb_TmpSignalConversionAtLookupTableDynamicInport3[1] = look1_binlxpw
    (G2p_EKF_U.Voltage, G2p_EKF_ConstP.SOC_OCVtable_25_bp01Data,
     G2p_EKF_ConstP.pooled3, 20U);
  rtb_TmpSignalConversionAtLookupTableDynamicInport3[2] = look1_binlxpw
    (G2p_EKF_U.Voltage, G2p_EKF_ConstP.SOC_OCVtable_45_bp01Data,
     G2p_EKF_ConstP.pooled3, 20U);

  /* Dynamic Look-Up Table Block: '<S5>/Lookup Table Dynamic'
   * Input0  Data Type:  Floating Point real_T
   * Input1  Data Type:  Floating Point real_T
   * Input2  Data Type:  Floating Point real_T
   * Output0 Data Type:  Floating Point real_T
   * Lookup Method: Linear_Endpoint
   *
   */
  LookUp_real_T_real_T( &(rtb_LookupTableDynamic),
                       &rtb_TmpSignalConversionAtLookupTableDynamicInport3[0],
                       G2p_EKF_U.Temperature, G2p_EKF_ConstP.Constant_Value, 2U);
  if (G2p_EKF_DW.icLoad != 0) {
    G2p_EKF_DW.Delay_DSTATE = rtb_LookupTableDynamic;
  }

  rtb_Sum = G2p_EKF_U.Current / (3600.0 * look1_binlxpw(G2p_EKF_U.Temperature,
    G2p_EKF_ConstP.pooled4, G2p_EKF_ConstP.Temp_Capacitytable1_tableData, 2U)) +
    G2p_EKF_DW.Delay_DSTATE;
  G2p_EKF_Y.SOC = rtb_Sum;
  rtb_Divide6 = look2_binlxpw(rtb_Sum, G2p_EKF_U.Temperature,
    G2p_EKF_ConstP.pooled3, G2p_EKF_ConstP.pooled4,
    G2p_EKF_ConstP.SOC_OCVtable_tableData, G2p_EKF_ConstP.pooled7, 21U) * 7.0;
  rtb_Sum_j = look2_binlxpw(rtb_Sum, G2p_EKF_U.Temperature,
    G2p_EKF_ConstP.pooled3, G2p_EKF_ConstP.pooled4,
    G2p_EKF_ConstP.SOC_Rdtable_tableData, G2p_EKF_ConstP.pooled7, 21U) / 60.0 *
    7.0;
  rtb_Product2 = look2_binlxpw(rtb_Sum, G2p_EKF_U.Temperature,
    G2p_EKF_ConstP.pooled3, G2p_EKF_ConstP.pooled4,
    G2p_EKF_ConstP.SOC_Cdtable_tableData, G2p_EKF_ConstP.pooled7, 21U) / 60.0 *
    7.0 * rtb_Sum_j;
  rtb_Sum1_g = exp(-1.0 / rtb_Product2);
  rtb_Sum_j = (1.0 - rtb_Sum1_g) * G2p_EKF_U.Current * rtb_Sum_j + rtb_Sum1_g *
    G2p_EKF_DW.UnitDelay1_DSTATE;
  rtb_Sum1_g = (look2_binlxpw(rtb_Sum, G2p_EKF_U.Temperature,
    G2p_EKF_ConstP.pooled3, G2p_EKF_ConstP.pooled4,
    G2p_EKF_ConstP.SOC_Ritable_tableData, G2p_EKF_ConstP.pooled7, 21U) / 60.0 *
                7.0 * G2p_EKF_U.Current + rtb_Sum_j) + rtb_Divide6;
  G2p_EKF_Y.ModelVoltage = rtb_Sum1_g;
  rtb_Sum1_g = G2p_EKF_U.Voltage - rtb_Sum1_g;
  rtb_Sum_b = rtb_Divide6 - G2p_EKF_DW.Delay_DSTATE_j[0];
  G2p_EKF_DW.buf_h[(int32_T)G2p_EKF_DW.n_g - 1] = rtb_Sum_b;
  if (G2p_EKF_DW.buffull_o != 0.0) {
    rtb_Sum5 = G2p_EKF_DW.buf_h[0];
    for (k = 0; k < 9; k++) {
      rtb_Sum5 += G2p_EKF_DW.buf_h[k + 1];
    }

    rtb_Sum_b = rtb_Sum5 / 10.0;
  }

  G2p_EKF_DW.n_g++;
  if (G2p_EKF_DW.n_g > 10.0) {
    G2p_EKF_DW.n_g = 1.0;
    G2p_EKF_DW.buffull_o = 1.0;
  }

  rtb_Sum5 = rtb_Sum - G2p_EKF_DW.Delay1_DSTATE[0];
  G2p_EKF_DW.buf[(int32_T)G2p_EKF_DW.n - 1] = rtb_Sum5;
  if (G2p_EKF_DW.buffull != 0.0) {
    rtb_Sum5 = G2p_EKF_DW.buf[0];
    for (k = 0; k < 9; k++) {
      rtb_Sum5 += G2p_EKF_DW.buf[k + 1];
    }

    rtb_Sum5 /= 10.0;
  }

  G2p_EKF_DW.n++;
  if (G2p_EKF_DW.n > 10.0) {
    G2p_EKF_DW.n = 1.0;
    G2p_EKF_DW.buffull = 1.0;
  }

  if (fabs(rtb_Sum5) > 2.0E-5) {
    rtb_Sum_b = fabs(rtb_Sum_b / rtb_Sum5);
  } else {
    rtb_Sum_b = G2p_EKF_DW.Delay2_DSTATE;
  }

  G2p_EKF_DW.buf_c[(int32_T)G2p_EKF_DW.n_c - 1] = rtb_Sum_b;
  if (G2p_EKF_DW.buffull_p != 0.0) {
    rtb_Sum5 = G2p_EKF_DW.buf_c[0];
    for (k = 0; k < 9; k++) {
      rtb_Sum5 += G2p_EKF_DW.buf_c[k + 1];
    }

    rtb_Sum_b = rtb_Sum5 / 10.0;
  }

  G2p_EKF_DW.n_c++;
  if (G2p_EKF_DW.n_c > 10.0) {
    G2p_EKF_DW.n_c = 1.0;
    G2p_EKF_DW.buffull_p = 1.0;
  }

  K_idx_0 = exp(-(1.0 / rtb_Product2));
  A[0] = 1.0;
  A[2] = 0.0;
  A[1] = 0.0;
  A[3] = K_idx_0;
  for (k = 0; k < 2; k++) {
    A_0[k] = 0.0;
    A_0[k] += A[k] * G2p_EKF_DW.Delay3_DSTATE[0];
    rtb_Sum5 = A[k + 2];
    A_0[k] += rtb_Sum5 * G2p_EKF_DW.Delay3_DSTATE[1];
    A_0[k + 2] = 0.0;
    A_0[k + 2] += A[k] * G2p_EKF_DW.Delay3_DSTATE[2];
    A_0[k + 2] += rtb_Sum5 * G2p_EKF_DW.Delay3_DSTATE[3];
    Pp[k] = (A_0[k + 2] * 0.0 + A_0[k]) + Q[k];
    Pp[k + 2] = (A_0[k + 2] * K_idx_0 + A_0[k] * 0.0) + Q[k + 2];
  }

  K_idx_0 = rtb_Sum_b * Pp[0];
  rtb_Sum5 = 1.0 / (((K_idx_0 + Pp[1]) * rtb_Sum_b + (rtb_Sum_b * Pp[2] + Pp[3]))
                    + 0.1);
  K_idx_0 = (K_idx_0 + Pp[2]) * rtb_Sum5;
  rtb_Sum5 *= Pp[1] * rtb_Sum_b + Pp[3];
  rtb_Product2 = K_idx_0 * rtb_Sum1_g;
  rtb_Sum1_g *= rtb_Sum5;
  rtb_Product2 += rtb_Sum;
  G2p_EKF_DW.icLoad = 0U;
  if (rtb_Product2 > 1.0) {
    G2p_EKF_DW.Delay_DSTATE = 1.0;
  } else if (rtb_Product2 < 0.0) {
    G2p_EKF_DW.Delay_DSTATE = 0.0;
  } else {
    G2p_EKF_DW.Delay_DSTATE = rtb_Product2;
  }

  G2p_EKF_DW.UnitDelay1_DSTATE = rtb_Sum1_g + rtb_Sum_j;
  for (k = 0; k < 9; k++) {
    G2p_EKF_DW.Delay_DSTATE_j[k] = G2p_EKF_DW.Delay_DSTATE_j[k + 1];
    G2p_EKF_DW.Delay1_DSTATE[k] = G2p_EKF_DW.Delay1_DSTATE[k + 1];
  }

  G2p_EKF_DW.Delay_DSTATE_j[9] = rtb_Divide6;
  G2p_EKF_DW.Delay1_DSTATE[9] = rtb_Sum;
  if (rtb_Sum_b > 10.0) {
    G2p_EKF_DW.Delay2_DSTATE = 10.0;
  } else if (rtb_Sum_b < 0.0) {
    G2p_EKF_DW.Delay2_DSTATE = 0.0;
  } else {
    G2p_EKF_DW.Delay2_DSTATE = rtb_Sum_b;
  }

  rtb_Sum = K_idx_0 * rtb_Sum_b;
  rtb_Sum_b *= rtb_Sum5;
  for (k = 0; k < 2; k++) {
    Delay3_DSTATE_tmp = k << 1;
    Delay3_DSTATE_tmp_0 = Delay3_DSTATE_tmp + 1;
    G2p_EKF_DW.Delay3_DSTATE[Delay3_DSTATE_tmp] = Pp[Delay3_DSTATE_tmp] -
      (Pp[Delay3_DSTATE_tmp_0] * K_idx_0 + Pp[Delay3_DSTATE_tmp] * rtb_Sum);
    G2p_EKF_DW.Delay3_DSTATE[Delay3_DSTATE_tmp_0] = Pp[Delay3_DSTATE_tmp_0] -
      (Pp[Delay3_DSTATE_tmp_0] * rtb_Sum5 + Pp[Delay3_DSTATE_tmp] * rtb_Sum_b);
  }
}

/* Model initialize function */
void G2p_EKF_initialize(void)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatus(G2p_EKF_M, (NULL));

  /* states (dwork) */
  (void) memset((void *)&G2p_EKF_DW, 0,
                sizeof(DW_G2p_EKF));

  /* external inputs */
  (void)memset(&G2p_EKF_U, 0, sizeof(ExtU_G2p_EKF));

  /* external outputs */
  (void) memset((void *)&G2p_EKF_Y, 0,
                sizeof(ExtY_G2p_EKF));
  G2p_EKF_DW.icLoad = 1U;
  G2p_EKF_DW.Delay3_DSTATE[0] = 100.0;
  G2p_EKF_DW.Delay3_DSTATE[1] = 100.0;
  G2p_EKF_DW.Delay3_DSTATE[2] = 100.0;
  G2p_EKF_DW.Delay3_DSTATE[3] = 100.0;
  G2p_EKF_DW.n_g = 1.0;
  G2p_EKF_DW.buffull_o = 0.0;
  G2p_EKF_DW.n = 1.0;
  G2p_EKF_DW.buffull = 0.0;
  G2p_EKF_DW.n_c = 1.0;
  memset(&G2p_EKF_DW.buf_h[0], 0, 10U * sizeof(real_T));
  memset(&G2p_EKF_DW.buf[0], 0, 10U * sizeof(real_T));
  memset(&G2p_EKF_DW.buf_c[0], 0, 10U * sizeof(real_T));
  G2p_EKF_DW.buffull_p = 0.0;
}

/* File trailer for Real-Time Workshop generated code.
 *
 * [EOF] G2p_EKF.c
 */
