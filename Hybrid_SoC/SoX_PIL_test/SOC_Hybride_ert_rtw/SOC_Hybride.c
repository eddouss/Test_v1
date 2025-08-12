/*
 * File: SOC_Hybride.c
 *
 * Code generated for Simulink model 'SOC_Hybride'.
 *
 * Model version                  : 1.36
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Tue Jun 17 03:26:43 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "SOC_Hybride.h"
#include "rtwtypes.h"
#include <string.h>
#include <math.h>
#include "math.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern real32_T rt_hypotf_snf(real32_T u0, real32_T u1);
static real32_T look2_iflf_pbinlc(real32_T u0, real32_T u1, const real32_T bp0[],
  const real32_T bp1[], const real32_T table[], uint32_T prevIndex[], const
  uint32_T maxIndex[], uint32_T stride);
static int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator);

/* Forward declaration for local functions */
static real32_T xnrm2(int32_T n, const real32_T x[27], int32_T ix0);
static void xgemv(int32_T m, int32_T n, const real32_T A[27], int32_T ia0, const
                  real32_T x[27], int32_T ix0, real32_T y[3]);
static void xgerc(int32_T m, int32_T n, real32_T alpha1, int32_T ix0, const
                  real32_T y[3], real32_T A[27], int32_T ia0);
static void qr(const real32_T A[27], real32_T b_Q[27], real32_T R[9]);
static void rotate(real32_T x, real32_T y, real32_T *c, real32_T *s, real32_T *r);
static real32_T xnrm2_o(int32_T n, const real32_T x[7], int32_T ix0);
static real_T rtGetNaN(void);
static real32_T rtGetNaNF(void);
extern real_T rtInf;
extern real_T rtMinusInf;
extern real_T rtNaN;
extern real32_T rtInfF;
extern real32_T rtMinusInfF;
extern real32_T rtNaNF;
static boolean_T rtIsInf(real_T value);
static boolean_T rtIsInfF(real32_T value);
static boolean_T rtIsNaN(real_T value);
static boolean_T rtIsNaNF(real32_T value);
real_T rtNaN = -(real_T)NAN;
real_T rtInf = (real_T)INFINITY;
real_T rtMinusInf = -(real_T)INFINITY;
real32_T rtNaNF = -(real32_T)NAN;
real32_T rtInfF = (real32_T)INFINITY;
real32_T rtMinusInfF = -(real32_T)INFINITY;

/* Return rtNaN needed by the generated code. */
static real_T rtGetNaN(void)
{
  return rtNaN;
}

/* Return rtNaNF needed by the generated code. */
static real32_T rtGetNaNF(void)
{
  return rtNaNF;
}

/* Test if value is infinite */
static boolean_T rtIsInf(real_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if single-precision value is infinite */
static boolean_T rtIsInfF(real32_T value)
{
  return (boolean_T)isinf(value);
}

/* Test if value is not a number */
static boolean_T rtIsNaN(real_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

/* Test if single-precision value is not a number */
static boolean_T rtIsNaNF(real32_T value)
{
  return (boolean_T)(isnan(value) != 0);
}

static real32_T look2_iflf_pbinlc(real32_T u0, real32_T u1, const real32_T bp0[],
  const real32_T bp1[], const real32_T table[], uint32_T prevIndex[], const
  uint32_T maxIndex[], uint32_T stride)
{
  real32_T fractions[2];
  real32_T frac;
  real32_T yL_0d0;
  real32_T yL_0d1;
  uint32_T bpIndices[2];
  uint32_T bpIdx;
  uint32_T found;
  uint32_T iLeft;
  uint32_T iRght;

  /* Column-major Lookup 2-D
     Search method: 'binary'
     Use previous index: 'on'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'on'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    bpIdx = 0U;
    frac = 0.0F;
  } else if (u0 < bp0[maxIndex[0U]]) {
    /* Binary Search using Previous Index */
    bpIdx = prevIndex[0U];
    iLeft = 0U;
    iRght = maxIndex[0U];
    found = 0U;
    while (found == 0U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx - 1U;
        bpIdx = ((bpIdx + iLeft) - 1U) >> 1U;
      } else if (u0 < bp0[bpIdx + 1U]) {
        found = 1U;
      } else {
        iLeft = bpIdx + 1U;
        bpIdx = ((bpIdx + iRght) + 1U) >> 1U;
      }
    }

    frac = (u0 - bp0[bpIdx]) / (bp0[bpIdx + 1U] - bp0[bpIdx]);
  } else {
    bpIdx = maxIndex[0U] - 1U;
    frac = 1.0F;
  }

  prevIndex[0U] = bpIdx;
  fractions[0U] = frac;
  bpIndices[0U] = bpIdx;

  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'on'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u1 <= bp1[0U]) {
    bpIdx = 0U;
    frac = 0.0F;
  } else if (u1 < bp1[maxIndex[1U]]) {
    /* Binary Search using Previous Index */
    bpIdx = prevIndex[1U];
    iLeft = 0U;
    iRght = maxIndex[1U];
    found = 0U;
    while (found == 0U) {
      if (u1 < bp1[bpIdx]) {
        iRght = bpIdx - 1U;
        bpIdx = ((bpIdx + iLeft) - 1U) >> 1U;
      } else if (u1 < bp1[bpIdx + 1U]) {
        found = 1U;
      } else {
        iLeft = bpIdx + 1U;
        bpIdx = ((bpIdx + iRght) + 1U) >> 1U;
      }
    }

    frac = (u1 - bp1[bpIdx]) / (bp1[bpIdx + 1U] - bp1[bpIdx]);
  } else {
    bpIdx = maxIndex[1U] - 1U;
    frac = 1.0F;
  }

  prevIndex[1U] = bpIdx;

  /* Column-major Interpolation 2-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'wrapping'
   */
  iLeft = bpIdx * stride + bpIndices[0U];
  yL_0d0 = table[iLeft];
  yL_0d0 += (table[iLeft + 1U] - yL_0d0) * fractions[0U];
  iLeft += stride;
  yL_0d1 = table[iLeft];
  return (((table[iLeft + 1U] - yL_0d1) * fractions[0U] + yL_0d1) - yL_0d0) *
    frac + yL_0d0;
}

static int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator)
{
  return (((numerator < 0) != (denominator < 0)) && (numerator % denominator !=
           0) ? -1 : 0) + numerator / denominator;
}

/* Function for MATLAB Function: '<S10>/MATLAB Function' */
static real32_T xnrm2(int32_T n, const real32_T x[27], int32_T ix0)
{
  int32_T k;
  real32_T y;
  y = 0.0F;
  if (n >= 1) {
    if (n == 1) {
      y = fabsf(x[ix0 - 1]);
    } else {
      int32_T kend;
      real32_T scale;
      scale = 1.29246971E-26F;
      kend = ix0 + n;
      for (k = ix0; k < kend; k++) {
        real32_T absxk;
        absxk = fabsf(x[k - 1]);
        if (absxk > scale) {
          real32_T t;
          t = scale / absxk;
          y = y * t * t + 1.0F;
          scale = absxk;
        } else {
          real32_T t;
          t = absxk / scale;
          y += t * t;
        }
      }

      y = scale * sqrtf(y);
    }
  }

  return y;
}

real32_T rt_hypotf_snf(real32_T u0, real32_T u1)
{
  real32_T a;
  real32_T b;
  real32_T y;
  a = fabsf(u0);
  b = fabsf(u1);
  if (a < b) {
    a /= b;
    y = sqrtf(a * a + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = sqrtf(b * b + 1.0F) * a;
  } else if (rtIsNaNF(b)) {
    y = (rtNaNF);
  } else {
    y = a * 1.41421354F;
  }

  return y;
}

/* Function for MATLAB Function: '<S10>/MATLAB Function' */
static void xgemv(int32_T m, int32_T n, const real32_T A[27], int32_T ia0, const
                  real32_T x[27], int32_T ix0, real32_T y[3])
{
  int32_T b_iy;
  int32_T ia;
  if ((m != 0) && (n != 0)) {
    int32_T b;
    if (n - 1 >= 0) {
      memset(&y[0], 0, (uint32_T)n * sizeof(real32_T));
    }

    b = (n - 1) * 9 + ia0;
    for (b_iy = ia0; b_iy <= b; b_iy += 9) {
      int32_T d;
      real32_T c;
      c = 0.0F;
      d = (b_iy + m) - 1;
      for (ia = b_iy; ia <= d; ia++) {
        c += x[((ix0 + ia) - b_iy) - 1] * A[ia - 1];
      }

      ia = div_nde_s32_floor(b_iy - ia0, 9);
      y[ia] += c;
    }
  }
}

/* Function for MATLAB Function: '<S10>/MATLAB Function' */
static void xgerc(int32_T m, int32_T n, real32_T alpha1, int32_T ix0, const
                  real32_T y[3], real32_T A[27], int32_T ia0)
{
  int32_T ijA;
  int32_T j;
  if (!(alpha1 == 0.0F)) {
    int32_T jA;
    jA = ia0;
    for (j = 0; j < n; j++) {
      real32_T temp;
      temp = y[j];
      if (temp != 0.0F) {
        int32_T b;
        temp *= alpha1;
        b = (m + jA) - 1;
        for (ijA = jA; ijA <= b; ijA++) {
          A[ijA - 1] += A[((ix0 + ijA) - jA) - 1] * temp;
        }
      }

      jA += 9;
    }
  }
}

/* Function for MATLAB Function: '<S10>/MATLAB Function' */
static void qr(const real32_T A[27], real32_T b_Q[27], real32_T R[9])
{
  int32_T b_coltop;
  int32_T b_lastv;
  int32_T c_k;
  int32_T d_i;
  int32_T exitg1;
  int32_T ii;
  int32_T knt;
  real32_T tau[3];
  real32_T work[3];
  real32_T atmp;
  real32_T b_A;
  real32_T beta1;
  boolean_T exitg2;
  memcpy(&b_Q[0], &A[0], 27U * sizeof(real32_T));
  work[0] = 0.0F;
  work[1] = 0.0F;
  work[2] = 0.0F;
  for (d_i = 0; d_i < 3; d_i++) {
    ii = d_i * 9 + d_i;
    atmp = b_Q[ii];
    b_lastv = ii + 2;
    tau[d_i] = 0.0F;
    beta1 = xnrm2(8 - d_i, b_Q, ii + 2);
    if (beta1 != 0.0F) {
      b_A = b_Q[ii];
      beta1 = rt_hypotf_snf(b_A, beta1);
      if (b_A >= 0.0F) {
        beta1 = -beta1;
      }

      if (fabsf(beta1) < 9.86076132E-32F) {
        knt = 0;
        b_coltop = (ii - d_i) + 9;
        do {
          knt++;
          for (c_k = b_lastv; c_k <= b_coltop; c_k++) {
            b_Q[c_k - 1] *= 1.01412048E+31F;
          }

          beta1 *= 1.01412048E+31F;
          atmp *= 1.01412048E+31F;
        } while ((fabsf(beta1) < 9.86076132E-32F) && (knt < 20));

        beta1 = rt_hypotf_snf(atmp, xnrm2(8 - d_i, b_Q, ii + 2));
        if (atmp >= 0.0F) {
          beta1 = -beta1;
        }

        tau[d_i] = (beta1 - atmp) / beta1;
        atmp = 1.0F / (atmp - beta1);
        for (c_k = b_lastv; c_k <= b_coltop; c_k++) {
          b_Q[c_k - 1] *= atmp;
        }

        for (b_lastv = 0; b_lastv < knt; b_lastv++) {
          beta1 *= 9.86076132E-32F;
        }

        atmp = beta1;
      } else {
        tau[d_i] = (beta1 - b_A) / beta1;
        atmp = 1.0F / (b_A - beta1);
        knt = (ii - d_i) + 9;
        for (b_coltop = b_lastv; b_coltop <= knt; b_coltop++) {
          b_Q[b_coltop - 1] *= atmp;
        }

        atmp = beta1;
      }
    }

    b_Q[ii] = atmp;
    if (d_i + 1 < 3) {
      b_Q[ii] = 1.0F;
      if (tau[d_i] != 0.0F) {
        b_lastv = 9 - d_i;
        knt = (ii - d_i) + 8;
        while ((b_lastv > 0) && (b_Q[knt] == 0.0F)) {
          b_lastv--;
          knt--;
        }

        knt = 2 - d_i;
        exitg2 = false;
        while ((!exitg2) && (knt > 0)) {
          b_coltop = ((knt - 1) * 9 + ii) + 9;
          c_k = b_coltop;
          do {
            exitg1 = 0;
            if (c_k + 1 <= b_coltop + b_lastv) {
              if (b_Q[c_k] != 0.0F) {
                exitg1 = 1;
              } else {
                c_k++;
              }
            } else {
              knt--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        b_lastv = 0;
        knt = 0;
      }

      if (b_lastv > 0) {
        xgemv(b_lastv, knt, b_Q, ii + 10, b_Q, ii + 1, work);
        xgerc(b_lastv, knt, -tau[d_i], ii + 1, work, b_Q, ii + 10);
      }

      b_Q[ii] = atmp;
    }
  }

  for (d_i = 0; d_i < 3; d_i++) {
    for (ii = 0; ii <= d_i; ii++) {
      R[ii + 3 * d_i] = b_Q[9 * d_i + ii];
    }

    for (ii = d_i + 2; ii < 4; ii++) {
      R[(ii + 3 * d_i) - 1] = 0.0F;
    }

    work[d_i] = 0.0F;
  }

  for (d_i = 2; d_i >= 0; d_i--) {
    ii = (d_i * 9 + d_i) + 10;
    if (d_i + 1 < 3) {
      b_Q[ii - 10] = 1.0F;
      if (tau[d_i] != 0.0F) {
        b_lastv = 9 - d_i;
        knt = ii - d_i;
        while ((b_lastv > 0) && (b_Q[knt - 2] == 0.0F)) {
          b_lastv--;
          knt--;
        }

        knt = 2 - d_i;
        exitg2 = false;
        while ((!exitg2) && (knt > 0)) {
          b_coltop = (knt - 1) * 9 + ii;
          c_k = b_coltop;
          do {
            exitg1 = 0;
            if (c_k <= (b_coltop + b_lastv) - 1) {
              if (b_Q[c_k - 1] != 0.0F) {
                exitg1 = 1;
              } else {
                c_k++;
              }
            } else {
              knt--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        b_lastv = 0;
        knt = 0;
      }

      if (b_lastv > 0) {
        xgemv(b_lastv, knt, b_Q, ii, b_Q, ii - 9, work);
        xgerc(b_lastv, knt, -tau[d_i], ii - 9, work, b_Q, ii);
      }
    }

    b_lastv = ii - d_i;
    for (knt = ii - 8; knt < b_lastv; knt++) {
      b_Q[knt - 1] *= -tau[d_i];
    }

    b_Q[ii - 10] = 1.0F - tau[d_i];
    for (b_lastv = 0; b_lastv < d_i; b_lastv++) {
      b_Q[(ii - b_lastv) - 11] = 0.0F;
    }
  }
}

/* Function for MATLAB Function: '<S10>/MATLAB Function' */
static void rotate(real32_T x, real32_T y, real32_T *c, real32_T *s, real32_T *r)
{
  real32_T absx;
  real32_T absy;
  real32_T rho;
  real32_T xx;
  real32_T yy;
  absx = fabsf(x);
  absy = fabsf(y);
  if (absy == 0.0F) {
    *c = 1.0F;
    *s = 0.0F;
    *r = x;
  } else if (absx == 0.0F) {
    *c = 0.0F;
    *s = 1.0F;
    *r = y;
  } else {
    absy += absx;
    xx = x / absy;
    yy = y / absy;
    absx = fabsf(xx);
    rho = rt_hypotf_snf(absx, fabsf(yy));
    *c = absx / rho;
    xx /= absx;
    *s = xx * yy / rho;
    *r = rho * absy * xx;
  }
}

/* Function for MATLAB Function: '<S10>/updatePy' */
static real32_T xnrm2_o(int32_T n, const real32_T x[7], int32_T ix0)
{
  int32_T k;
  real32_T y;
  y = 0.0F;
  if (n >= 1) {
    if (n == 1) {
      y = fabsf(x[ix0 - 1]);
    } else {
      int32_T kend;
      real32_T scale;
      scale = 1.29246971E-26F;
      kend = ix0 + n;
      for (k = ix0; k < kend; k++) {
        real32_T absxk;
        absxk = fabsf(x[k - 1]);
        if (absxk > scale) {
          real32_T t;
          t = scale / absxk;
          y = y * t * t + 1.0F;
          scale = absxk;
        } else {
          real32_T t;
          t = absxk / scale;
          y += t * t;
        }
      }

      y = scale * sqrtf(y);
    }
  }

  return y;
}

/* Model step function */
void SOC_Hybride_step(void)
{
  /* local scratch DWork variables */
  int32_T ForEach_itr;
  int32_T ForEach_itr_p;
  int32_T ForEach_itr_i;
  real_T b[49];
  real_T y[7];
  int32_T i;
  int32_T iAcol;
  int32_T rtb_MathFunction_tmp;
  int32_T rtb_X1_tmp;
  real32_T a__1[27];
  real32_T residual_1[27];
  real32_T residual[21];
  real32_T rtb_ImpAsg_InsertedFor_Wm_ixk1_[21];
  real32_T rtb_X1[21];
  real32_T rtb_Gain_i[9];
  real32_T rtb_MathFunction[9];
  real32_T A[7];
  real32_T residual_0[7];
  real32_T rtb_ImpAsg_InsertedFor_Wm_iy_i_[7];
  real32_T rtb_ImpAsg_InsertedFor_y_at_inp[7];
  real32_T rtb_Y1[7];
  real32_T b_c[3];
  real32_T rtb_Product5[3];
  real32_T rtb_Sum_e[3];
  real32_T rtb_SumofElements[3];
  real32_T s[3];
  real32_T x[3];
  real32_T absxk;
  real32_T nrmx;
  real32_T rtb_Merge;
  real32_T rtb_Sum_i;
  real32_T rtb_Switch;
  real32_T rtb_Switch_a;
  real32_T rtb_Switch_cu;
  real32_T rtb_Switch_p;
  real32_T scale;
  real32_T t;
  int8_T rtAction;
  int8_T rtPrevAction;
  boolean_T errorCondition;

  /* Outputs for Iterator SubSystem: '<Root>/SOC_Hybride' incorporates:
   *  ForEach: '<S1>/For Each'
   */
  for (ForEach_itr = 0; ForEach_itr < 416; ForEach_itr++) {
    /* Delay: '<S1>/Delay' incorporates:
     *  ForEachSliceSelector generated from: '<S1>/SOC0'
     *  Inport: '<Root>/SOC0'
     */
    if (rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad) {
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE = rtU.SOC0[ForEach_itr];
    }

    /* Switch: '<S5>/Switch' incorporates:
     *  Constant: '<S5>/Constant'
     *  Constant: '<S5>/Constant1'
     *  Delay: '<S5>/last_valid_Current_state'
     *  Inport: '<Root>/Current'
     *  Logic: '<S5>/Logical Operator'
     *  RelationalOperator: '<S5>/IsNaN'
     *  RelationalOperator: '<S5>/IsNaN1'
     *  RelationalOperator: '<S5>/Relational Operator'
     *  RelationalOperator: '<S5>/Relational Operator3'
     */
    if (rtIsNaNF(rtU.Current) || rtIsInfF(rtU.Current) || (rtU.Current < -200.0F)
        || (rtU.Current > 200.0F)) {
      rtb_Switch = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state;
    } else {
      rtb_Switch = rtU.Current;
    }

    /* End of Switch: '<S5>/Switch' */

    /* Switch: '<S4>/Switch' incorporates:
     *  Constant: '<S4>/Constant'
     *  Constant: '<S4>/Constant1'
     *  Delay: '<S4>/last_valid_Current_state'
     *  ForEachSliceSelector generated from: '<S1>/CellVoltage'
     *  Inport: '<Root>/CellVoltage'
     *  Logic: '<S4>/Logical Operator'
     *  RelationalOperator: '<S4>/IsNaN'
     *  RelationalOperator: '<S4>/IsNaN1'
     *  RelationalOperator: '<S4>/Relational Operator'
     *  RelationalOperator: '<S4>/Relational Operator3'
     */
    if (rtIsNaNF(rtU.CellVoltage[ForEach_itr]) || rtIsInfF
        (rtU.CellVoltage[ForEach_itr]) || (rtU.CellVoltage[ForEach_itr] < 2.4) ||
        (rtU.CellVoltage[ForEach_itr] > 3.7)) {
      rtb_Switch_cu = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_n;
    } else {
      rtb_Switch_cu = rtU.CellVoltage[ForEach_itr];
    }

    /* End of Switch: '<S4>/Switch' */

    /* Switch: '<S6>/Switch' incorporates:
     *  Constant: '<S6>/Constant'
     *  Constant: '<S6>/Constant1'
     *  Delay: '<S6>/last_valid_Current_state'
     *  ForEachSliceSelector generated from: '<S1>/CellTemperature'
     *  Inport: '<Root>/CellTemperature'
     *  Logic: '<S6>/Logical Operator'
     *  RelationalOperator: '<S6>/IsNaN'
     *  RelationalOperator: '<S6>/IsNaN1'
     *  RelationalOperator: '<S6>/Relational Operator'
     *  RelationalOperator: '<S6>/Relational Operator3'
     */
    if (rtIsNaNF(rtU.CellTemperature[ForEach_itr]) || rtIsInfF
        (rtU.CellTemperature[ForEach_itr]) || (rtU.CellTemperature[ForEach_itr] <
         250.0F) || (rtU.CellTemperature[ForEach_itr] > 400.0F)) {
      rtb_Switch_p = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_h;
    } else {
      rtb_Switch_p = rtU.CellTemperature[ForEach_itr];
    }

    /* End of Switch: '<S6>/Switch' */

    /* If: '<S1>/If' incorporates:
     *  Delay: '<S1>/Delay'
     */
    rtPrevAction = rtDW.CoreSubsys[ForEach_itr].If_ActiveSubsystem;
    rtAction = (int8_T)!(rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE <= 0.3F);
    rtDW.CoreSubsys[ForEach_itr].If_ActiveSubsystem = rtAction;
    if (rtAction == 0) {
      if (rtPrevAction != 0) {
        /* SystemReset for IfAction SubSystem: '<S1>/If Action Subsystem2' incorporates:
         *  ActionPort: '<S3>/Action Port'
         */
        /* SystemReset for Atomic SubSystem: '<S3>/UKF' */
        /* SystemReset for If: '<S1>/If' incorporates:
         *  Delay: '<S12>/last_valid_Current_state'
         *  Delay: '<S13>/last_valid_Current_state'
         *  Delay: '<S14>/last_valid_Current_state'
         *  Delay: '<S9>/Delay'
         */
        rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_n1 = 0.0F;
        rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_a = 0.0F;
        rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad_p = true;
        for (i = 0; i < 9; i++) {
          /* InitializeConditions for UnitDelay: '<S7>/Unit Delay - P' */
          rtDW.CoreSubsys[ForEach_itr].UnitDelayP_DSTATE[i] =
            rtConstP.UnitDelayP_InitialCondition[i];
        }

        rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_e = 0.0F;

        /* End of SystemReset for If: '<S1>/If' */
        /* End of SystemReset for SubSystem: '<S3>/UKF' */
        /* End of SystemReset for SubSystem: '<S1>/If Action Subsystem2' */
      }

      /* Outputs for IfAction SubSystem: '<S1>/If Action Subsystem2' incorporates:
       *  ActionPort: '<S3>/Action Port'
       */
      /* ForEachSliceAssignment generated from: '<S1>/cc//ukf' incorporates:
       *  Constant: '<S3>/Constant'
       *  SignalConversion generated from: '<S3>/SOC_UKF1'
       */
      rtY.ccukf[ForEach_itr] = 1.0;

      /* Outputs for Atomic SubSystem: '<S3>/UKF' */
      /* Switch: '<S12>/Switch' incorporates:
       *  Constant: '<S12>/Constant'
       *  Constant: '<S12>/Constant1'
       *  Delay: '<S12>/last_valid_Current_state'
       *  Gain: '<S3>/Gain'
       *  Logic: '<S12>/Logical Operator'
       *  RelationalOperator: '<S12>/IsNaN'
       *  RelationalOperator: '<S12>/IsNaN1'
       *  RelationalOperator: '<S12>/Relational Operator'
       *  RelationalOperator: '<S12>/Relational Operator3'
       */
      if (rtIsNaNF(-rtb_Switch) || rtIsInfF(-rtb_Switch) || (-rtb_Switch <
           -200.0F) || (-rtb_Switch > 200.0F)) {
        rtb_Merge = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_n1;
      } else {
        rtb_Merge = -rtb_Switch;
      }

      /* End of Switch: '<S12>/Switch' */

      /* Switch: '<S13>/Switch' incorporates:
       *  Constant: '<S13>/Constant'
       *  Constant: '<S13>/Constant1'
       *  Delay: '<S13>/last_valid_Current_state'
       *  Logic: '<S13>/Logical Operator'
       *  RelationalOperator: '<S13>/IsNaN'
       *  RelationalOperator: '<S13>/IsNaN1'
       *  RelationalOperator: '<S13>/Relational Operator'
       *  RelationalOperator: '<S13>/Relational Operator3'
       */
      if (rtIsNaNF(rtb_Switch_p) || rtIsInfF(rtb_Switch_p) || (rtb_Switch_p <
           250.0F) || (rtb_Switch_p > 400.0F)) {
        rtb_Switch_a = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_a;
      } else {
        rtb_Switch_a = rtb_Switch_p;
      }

      /* End of Switch: '<S13>/Switch' */

      /* Delay: '<S9>/Delay' incorporates:
       *  ForEachSliceSelector generated from: '<S1>/InitialR0'
       *  Inport: '<Root>/InitialR0'
       *  Reshape: '<S9>/Reshape'
       */
      if (rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad_p) {
        rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[0] =
          rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE;
        rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[1] =
          rtConstB.CoreSubsys.Conversion;
        rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[2] =
          rtU.InitialR0[ForEach_itr];
      }

      /* Product: '<S11>/Matrix Multiply' incorporates:
       *  Delay: '<S9>/Delay'
       *  Math: '<S10>/Math Function'
       */
      for (rtb_X1_tmp = 0; rtb_X1_tmp < 3; rtb_X1_tmp++) {
        rtb_MathFunction[3 * rtb_X1_tmp] = rtDW.CoreSubsys[ForEach_itr].
          Delay_DSTATE_p[0];
        rtb_MathFunction[3 * rtb_X1_tmp + 1] = rtDW.CoreSubsys[ForEach_itr].
          Delay_DSTATE_p[1];
        rtb_MathFunction[3 * rtb_X1_tmp + 2] = rtDW.CoreSubsys[ForEach_itr].
          Delay_DSTATE_p[2];
      }

      /* End of Product: '<S11>/Matrix Multiply' */

      /* Gain: '<S11>/Gain' incorporates:
       *  UnitDelay: '<S7>/Unit Delay - P'
       */
      for (i = 0; i < 9; i++) {
        rtb_Gain_i[i] = 1.73205078F * rtDW.CoreSubsys[ForEach_itr].
          UnitDelayP_DSTATE[i];
      }

      /* End of Gain: '<S11>/Gain' */

      /* Assignment: '<S11>/Assignment2' incorporates:
       *  Assignment: '<S11>/Assignment'
       */
      memset(&rtDW.CoreSubsys[ForEach_itr].Assignment2[0], 0, 21U * sizeof
             (real32_T));
      for (rtb_X1_tmp = 0; rtb_X1_tmp < 3; rtb_X1_tmp++) {
        /* Assignment: '<S11>/Assignment' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  Delay: '<S9>/Delay'
         */
        rtDW.CoreSubsys[ForEach_itr].Assignment2[rtb_X1_tmp] =
          rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[rtb_X1_tmp];

        /* Sum: '<S11>/Sum' incorporates:
         *  Gain: '<S11>/Gain'
         *  Math: '<S10>/Math Function'
         */
        rtb_Sum_i = rtb_MathFunction[3 * rtb_X1_tmp];
        scale = rtb_Gain_i[3 * rtb_X1_tmp];

        /* Assignment: '<S11>/Assignment1' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  Sum: '<S11>/Sum'
         */
        i = (rtb_X1_tmp + 1) * 3;
        rtDW.CoreSubsys[ForEach_itr].Assignment2[i] = rtb_Sum_i + scale;

        /* Assignment: '<S11>/Assignment2' incorporates:
         *  Sum: '<S11>/Sum1'
         */
        iAcol = (rtb_X1_tmp + 4) * 3;
        rtDW.CoreSubsys[ForEach_itr].Assignment2[iAcol] = rtb_Sum_i - scale;

        /* Sum: '<S11>/Sum' incorporates:
         *  Gain: '<S11>/Gain'
         *  Math: '<S10>/Math Function'
         */
        rtb_MathFunction_tmp = 3 * rtb_X1_tmp + 1;
        rtb_Sum_i = rtb_MathFunction[rtb_MathFunction_tmp];
        scale = rtb_Gain_i[rtb_MathFunction_tmp];

        /* Assignment: '<S11>/Assignment1' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  Sum: '<S11>/Sum'
         */
        rtDW.CoreSubsys[ForEach_itr].Assignment2[i + 1] = rtb_Sum_i + scale;

        /* Assignment: '<S11>/Assignment2' incorporates:
         *  Sum: '<S11>/Sum1'
         */
        rtDW.CoreSubsys[ForEach_itr].Assignment2[iAcol + 1] = rtb_Sum_i - scale;

        /* Sum: '<S11>/Sum' incorporates:
         *  Gain: '<S11>/Gain'
         *  Math: '<S10>/Math Function'
         */
        rtb_MathFunction_tmp = 3 * rtb_X1_tmp + 2;
        rtb_Sum_i = rtb_MathFunction[rtb_MathFunction_tmp];
        scale = rtb_Gain_i[rtb_MathFunction_tmp];

        /* Assignment: '<S11>/Assignment1' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  Sum: '<S11>/Sum'
         */
        rtDW.CoreSubsys[ForEach_itr].Assignment2[i + 2] = rtb_Sum_i + scale;

        /* Assignment: '<S11>/Assignment2' incorporates:
         *  Sum: '<S11>/Sum1'
         */
        rtDW.CoreSubsys[ForEach_itr].Assignment2[iAcol + 2] = rtb_Sum_i - scale;
      }

      /* Outputs for Iterator SubSystem: '<S10>/State function' incorporates:
       *  ForEach: '<S20>/For Each'
       */
      for (ForEach_itr_p = 0; ForEach_itr_p < 7; ForEach_itr_p++) {
        /* ForEachSliceSelector generated from: '<S20>/X' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  Lookup_n-D: '<S25>/C1'
         *  Lookup_n-D: '<S25>/R1'
         */
        nrmx = rtDW.CoreSubsys[ForEach_itr].Assignment2[3 * ForEach_itr_p];

        /* Lookup_n-D: '<S25>/R1' incorporates:
         *  ForEachSliceSelector generated from: '<S20>/X'
         *  Switch: '<S13>/Switch'
         */
        scale = look2_iflf_pbinlc(nrmx, rtb_Switch_a, rtConstP.pooled10,
          rtConstP.pooled11, rtConstP.R1_tableData, rtDW.CoreSubsys[ForEach_itr]
          .CoreSubsys_p[ForEach_itr_p].m_bpIndex, rtConstP.pooled14, 11U);

        /* Lookup_n-D: '<S25>/C1' incorporates:
         *  Switch: '<S13>/Switch'
         */
        t = look2_iflf_pbinlc(nrmx, rtb_Switch_a, rtConstP.pooled10,
                              rtConstP.pooled11, rtConstP.C1_tableData,
                              rtDW.CoreSubsys[ForEach_itr]
                              .CoreSubsys_p[ForEach_itr_p].m_bpIndex_j,
                              rtConstP.pooled14, 11U);

        /* Selector: '<S20>/Selector' incorporates:
         *  Constant: '<S20>/Constant'
         */
        rtb_Sum_i = rtConstP.pooled9[ForEach_itr_p];

        /* Sum: '<S25>/Add' incorporates:
         *  Gain: '<S25>/Gain'
         *  Product: '<S25>/Product'
         */
        nrmx += -9.92063519E-7F * rtb_Merge * rtDW.CoreSubsys[ForEach_itr].
          CoreSubsys_p[ForEach_itr_p].Probe[0];

        /* ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i' incorporates:
         *  Product: '<S20>/Product'
         *  Sum: '<S25>/Add'
         */
        rtb_ImpAsg_InsertedFor_Wm_ixk1_[3 * ForEach_itr_p] = rtb_Sum_i * nrmx;

        /* ForEachSliceAssignment generated from: '<S20>/xk1' incorporates:
         *  Sum: '<S25>/Add'
         */
        rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[3 *
          ForEach_itr_p] = nrmx;

        /* Sum: '<S25>/Add' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i'
         *  ForEachSliceAssignment generated from: '<S20>/xk1'
         *  ForEachSliceSelector generated from: '<S20>/X'
         *  Product: '<S25>/Divide1'
         *  Product: '<S25>/Divide2'
         *  Product: '<S25>/Product'
         *  Product: '<S25>/Product1'
         *  Sum: '<S25>/Add1'
         */
        i = 3 * ForEach_itr_p + 1;
        nrmx = rtDW.CoreSubsys[ForEach_itr].Assignment2[i];
        nrmx += (rtb_Merge / t - nrmx / (scale * t)) *
          rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[ForEach_itr_p].Probe[0];

        /* ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i' incorporates:
         *  Product: '<S20>/Product'
         *  Sum: '<S25>/Add'
         */
        rtb_ImpAsg_InsertedFor_Wm_ixk1_[i] = rtb_Sum_i * nrmx;

        /* ForEachSliceAssignment generated from: '<S20>/xk1' incorporates:
         *  Sum: '<S25>/Add'
         */
        rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[i] = nrmx;

        /* ForEachSliceSelector generated from: '<S20>/X' incorporates:
         *  ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i'
         *  ForEachSliceAssignment generated from: '<S20>/xk1'
         *  Sum: '<S25>/Add'
         */
        i = 3 * ForEach_itr_p + 2;

        /* Sum: '<S25>/Add' incorporates:
         *  Assignment: '<S11>/Assignment2'
         *  ForEachSliceSelector generated from: '<S20>/X'
         *  Product: '<S25>/Product'
         */
        nrmx = rtConstB.CoreSubsys.CoreSubsys_p.Conversion *
          rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[ForEach_itr_p].Probe[0] +
          rtDW.CoreSubsys[ForEach_itr].Assignment2[i];

        /* ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i' incorporates:
         *  Product: '<S20>/Product'
         *  Sum: '<S25>/Add'
         */
        rtb_ImpAsg_InsertedFor_Wm_ixk1_[i] = rtb_Sum_i * nrmx;

        /* ForEachSliceAssignment generated from: '<S20>/xk1' incorporates:
         *  Sum: '<S25>/Add'
         */
        rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[i] = nrmx;
      }

      /* End of Outputs for SubSystem: '<S10>/State function' */

      /* Sum: '<S10>/Sum of Elements' incorporates:
       *  ForEachSliceAssignment generated from: '<S20>/Wm_i*xk1_i'
       */
      for (rtb_X1_tmp = 0; rtb_X1_tmp < 3; rtb_X1_tmp++) {
        rtb_Sum_i = -0.0F;
        for (iAcol = 0; iAcol < 7; iAcol++) {
          rtb_Sum_i += rtb_ImpAsg_InsertedFor_Wm_ixk1_[iAcol * 3 + rtb_X1_tmp];
        }

        rtb_SumofElements[rtb_X1_tmp] = rtb_Sum_i;
      }

      /* End of Sum: '<S10>/Sum of Elements' */

      /* MATLAB Function: '<S10>/MATLAB Function' incorporates:
       *  ForEachSliceAssignment generated from: '<S20>/xk1'
       *  Sum: '<S10>/Sum of Elements'
       */
      rtb_Sum_i = rtb_SumofElements[0];
      t = rtb_SumofElements[1];
      nrmx = rtb_SumofElements[2];
      for (i = 0; i < 7; i++) {
        rtb_X1[3 * i] = rtDW.CoreSubsys[ForEach_itr].
          ImpAsg_InsertedFor_xk1_at_inpor[3 * i] - rtb_Sum_i;
        rtb_X1_tmp = 3 * i + 1;
        rtb_X1[rtb_X1_tmp] = rtDW.CoreSubsys[ForEach_itr].
          ImpAsg_InsertedFor_xk1_at_inpor[rtb_X1_tmp] - t;
        rtb_X1_tmp = 3 * i + 2;
        rtb_X1[rtb_X1_tmp] = rtDW.CoreSubsys[ForEach_itr].
          ImpAsg_InsertedFor_xk1_at_inpor[rtb_X1_tmp] - nrmx;
        y[i] = sqrt(fabs(rtConstP.pooled1[i]));
      }

      memset(&b[0], 0, 49U * sizeof(real_T));
      for (iAcol = 0; iAcol < 7; iAcol++) {
        b[iAcol + 7 * iAcol] = y[iAcol];
      }

      for (rtb_X1_tmp = 0; rtb_X1_tmp < 3; rtb_X1_tmp++) {
        for (iAcol = 0; iAcol < 7; iAcol++) {
          t = 0.0F;
          for (i = 0; i < 7; i++) {
            t += rtb_X1[3 * i + rtb_X1_tmp] * (real32_T)b[7 * iAcol + i];
          }

          residual[rtb_X1_tmp + 3 * iAcol] = t;
        }

        for (iAcol = 0; iAcol < 6; iAcol++) {
          residual_1[iAcol + 9 * rtb_X1_tmp] = residual[(iAcol + 1) * 3 +
            rtb_X1_tmp];
        }

        residual_1[9 * rtb_X1_tmp + 6] = (real32_T)
          rtConstP.MATLABFunction_Q[rtb_X1_tmp];
        residual_1[9 * rtb_X1_tmp + 7] = (real32_T)
          rtConstP.MATLABFunction_Q[rtb_X1_tmp + 3];
        residual_1[9 * rtb_X1_tmp + 8] = (real32_T)
          rtConstP.MATLABFunction_Q[rtb_X1_tmp + 6];
      }

      qr(residual_1, a__1, rtb_Gain_i);
      for (iAcol = 0; iAcol < 3; iAcol++) {
        if ((2 - iAcol) - 1 >= 0) {
          memset(&rtb_Gain_i[(iAcol << 2) + 1], 0, (uint32_T)(2 - iAcol) *
                 sizeof(real32_T));
        }

        b_c[iAcol] = 0.0F;
        s[iAcol] = 0.0F;
      }

      rotate(rtb_Gain_i[0], residual[0], &b_c[0], &s[0], &rtb_Gain_i[0]);
      for (i = 0; i < 2; i++) {
        t = residual[i + 1];
        for (rtb_X1_tmp = 0; rtb_X1_tmp <= i; rtb_X1_tmp++) {
          absxk = s[rtb_X1_tmp];
          rtb_Sum_i = absxk * t;
          nrmx = b_c[rtb_X1_tmp];
          iAcol = (i + 1) * 3 + rtb_X1_tmp;
          scale = rtb_Gain_i[iAcol];
          t = nrmx * t - absxk * scale;
          rtb_Gain_i[iAcol] = nrmx * scale + rtb_Sum_i;
        }

        rtb_X1_tmp = ((i + 1) * 3 + i) + 1;
        rotate(rtb_Gain_i[rtb_X1_tmp], t, &b_c[i + 1], &s[i + 1],
               &rtb_Gain_i[rtb_X1_tmp]);
      }

      /* Outputs for Iterator SubSystem: '<S10>/Measurement function' incorporates:
       *  ForEach: '<S19>/For Each'
       */
      for (ForEach_itr_i = 0; ForEach_itr_i < 7; ForEach_itr_i++) {
        /* Lookup_n-D: '<S23>/OCV Table' incorporates:
         *  ForEachSliceAssignment generated from: '<S20>/xk1'
         *  ForEachSliceSelector generated from: '<S19>/X'
         *  Switch: '<S13>/Switch'
         */
        t = look2_iflf_pbinlc(rtDW.CoreSubsys[ForEach_itr].
                              ImpAsg_InsertedFor_xk1_at_inpor[3 * ForEach_itr_i],
                              rtb_Switch_a, rtConstP.pooled10, rtConstP.pooled11,
                              rtConstP.OCVTable_tableData,
                              rtDW.CoreSubsys[ForEach_itr]
                              .CoreSubsys[ForEach_itr_i].m_bpIndex,
                              rtConstP.pooled14, 11U);

        /* Sum: '<S23>/Add2' incorporates:
         *  ForEachSliceAssignment generated from: '<S20>/xk1'
         *  ForEachSliceSelector generated from: '<S19>/X'
         *  Product: '<S23>/Product2'
         */
        rtb_Sum_i = (t - rtDW.CoreSubsys[ForEach_itr].
                     ImpAsg_InsertedFor_xk1_at_inpor[3 * ForEach_itr_i + 2] *
                     rtb_Merge) - rtDW.CoreSubsys[ForEach_itr].
          ImpAsg_InsertedFor_xk1_at_inpor[3 * ForEach_itr_i + 1];

        /* ForEachSliceAssignment generated from: '<S19>/Wm_i*y_i' incorporates:
         *  Constant: '<S19>/Constant'
         *  Product: '<S19>/Product'
         *  Selector: '<S19>/Selector'
         */
        rtb_ImpAsg_InsertedFor_Wm_iy_i_[ForEach_itr_i] =
          rtConstP.pooled9[ForEach_itr_i] * rtb_Sum_i;

        /* ForEachSliceAssignment generated from: '<S19>/y' */
        rtb_ImpAsg_InsertedFor_y_at_inp[ForEach_itr_i] = rtb_Sum_i;
      }

      /* End of Outputs for SubSystem: '<S10>/Measurement function' */

      /* Sum: '<S10>/Sum of Elements1' incorporates:
       *  ForEachSliceAssignment generated from: '<S19>/Wm_i*y_i'
       */
      rtb_Sum_i = -0.0F;
      for (rtb_X1_tmp = 0; rtb_X1_tmp < 7; rtb_X1_tmp++) {
        rtb_Sum_i += rtb_ImpAsg_InsertedFor_Wm_iy_i_[rtb_X1_tmp];
      }

      /* MATLAB Function: '<S10>/updatePy' incorporates:
       *  ForEachSliceAssignment generated from: '<S19>/y'
       *  MATLAB Function: '<S10>/MATLAB Function'
       *  Sum: '<S10>/Sum of Elements1'
       */
      for (i = 0; i < 7; i++) {
        rtb_Y1[i] = rtb_ImpAsg_InsertedFor_y_at_inp[i] - rtb_Sum_i;
        y[i] = sqrt(fabs(rtConstP.pooled1[i]));
      }

      memset(&b[0], 0, 49U * sizeof(real_T));
      for (iAcol = 0; iAcol < 7; iAcol++) {
        b[iAcol + 7 * iAcol] = y[iAcol];
      }

      for (rtb_X1_tmp = 0; rtb_X1_tmp < 7; rtb_X1_tmp++) {
        t = 0.0F;
        for (iAcol = 0; iAcol < 7; iAcol++) {
          t += (real32_T)b[7 * rtb_X1_tmp + iAcol] * rtb_Y1[iAcol];
        }

        residual_0[rtb_X1_tmp] = t;
      }

      for (rtb_X1_tmp = 0; rtb_X1_tmp < 6; rtb_X1_tmp++) {
        A[rtb_X1_tmp] = residual_0[rtb_X1_tmp + 1];
      }

      A[6] = 0.3F;
      nrmx = A[0];
      t = xnrm2_o(6, A, 2);
      if (t != 0.0F) {
        t = rt_hypotf_snf(A[0], t);
        if (A[0] >= 0.0F) {
          t = -t;
        }

        if (fabsf(t) < 9.86076132E-32F) {
          i = 0;
          do {
            i++;
            for (rtb_X1_tmp = 0; rtb_X1_tmp < 6; rtb_X1_tmp++) {
              A[rtb_X1_tmp + 1] *= 1.01412048E+31F;
            }

            t *= 1.01412048E+31F;
            nrmx *= 1.01412048E+31F;
          } while ((fabsf(t) < 9.86076132E-32F) && (i < 20));

          t = rt_hypotf_snf(nrmx, xnrm2_o(6, A, 2));
          if (nrmx >= 0.0F) {
            t = -t;
          }

          for (rtb_X1_tmp = 0; rtb_X1_tmp < i; rtb_X1_tmp++) {
            t *= 9.86076132E-32F;
          }

          nrmx = t;
        } else {
          nrmx = t;
        }
      }

      rotate(nrmx, residual_0[0], &scale, &absxk, &t);

      /* Math: '<S10>/Math Function' */
      for (i = 0; i < 7; i++) {
        rtb_MathFunction[i] = rtb_Y1[i];
      }

      /* End of Math: '<S10>/Math Function' */
      for (i = 0; i < 3; i++) {
        /* Product: '<S8>/Product1' */
        nrmx = 0.0F;
        for (rtb_X1_tmp = 0; rtb_X1_tmp < 7; rtb_X1_tmp++) {
          /* Product: '<S10>/Product5' incorporates:
           *  Constant: '<S10>/Constant'
           */
          scale = 0.0F;
          for (iAcol = 0; iAcol < 7; iAcol++) {
            scale += rtb_X1[3 * iAcol + i] * rtConstP.Constant_Value_f[7 *
              rtb_X1_tmp + iAcol];
          }

          /* Product: '<S8>/Product1' incorporates:
           *  Product: '<S10>/Product1'
           *  Product: '<S10>/Product5'
           */
          nrmx += scale * rtb_MathFunction[rtb_X1_tmp];
        }

        /* Product: '<S8>/Product1' incorporates:
         *  MATLAB Function: '<S10>/updatePy'
         *  Product: '<S10>/Product1'
         *  Product: '<S8>/Product6'
         *  Sum: '<S8>/Sum'
         */
        nrmx = nrmx / t / t;
        rtb_Sum_e[i] = nrmx;

        /* Product: '<S8>/Product5' incorporates:
         *  MATLAB Function: '<S10>/updatePy'
         *  Sum: '<S8>/Sum'
         */
        rtb_Product5[i] = nrmx * t;
      }

      /* MATLAB Function: '<S8>/updatePk' incorporates:
       *  Product: '<S8>/Product5'
       */
      for (i = 0; i < 1; i++) {
        for (iAcol = 0; iAcol < 3; iAcol++) {
          if ((2 - iAcol) - 1 >= 0) {
            memset(&rtb_Gain_i[(iAcol << 2) + 1], 0, (uint32_T)(2 - iAcol) *
                   sizeof(real32_T));
          }
        }

        errorCondition = (rtb_Gain_i[0] == 0.0F);
        if (!errorCondition) {
          errorCondition = (rtb_Gain_i[4] == 0.0F);
        }

        if (!errorCondition) {
          errorCondition = (rtb_Gain_i[8] == 0.0F);
        }

        if (!errorCondition) {
          x[0] = rtb_Product5[0];
          x[1] = rtb_Product5[1];
          x[2] = rtb_Product5[2];
          nrmx = 0.0F;
          scale = 1.29246971E-26F;
          for (rtb_X1_tmp = 0; rtb_X1_tmp < 3; rtb_X1_tmp++) {
            iAcol = 3 * rtb_X1_tmp;
            t = x[rtb_X1_tmp];
            for (rtb_MathFunction_tmp = 0; rtb_MathFunction_tmp < rtb_X1_tmp;
                 rtb_MathFunction_tmp++) {
              t -= rtb_Gain_i[rtb_MathFunction_tmp + iAcol] *
                x[rtb_MathFunction_tmp];
            }

            t /= rtb_Gain_i[rtb_X1_tmp + iAcol];
            x[rtb_X1_tmp] = t;
            absxk = fabsf(t);
            if (absxk > scale) {
              t = scale / absxk;
              nrmx = nrmx * t * t + 1.0F;
              scale = absxk;
            } else {
              t = absxk / scale;
              nrmx += t * t;
            }
          }

          nrmx = scale * sqrtf(nrmx);
          if (!(nrmx >= 1.0F)) {
            nrmx = sqrtf(1.0F - nrmx * nrmx);
            scale = fabsf(x[2]);
            if (scale == 0.0F) {
              b_c[2] = 1.0F;
              s[2] = 0.0F;
            } else {
              t = nrmx + scale;
              nrmx /= t;
              scale = x[2] / t;
              absxk = rt_hypotf_snf(nrmx, fabsf(scale));
              b_c[2] = nrmx / absxk;
              nrmx /= nrmx;
              s[2] = nrmx * scale / absxk;
              nrmx *= absxk * t;
            }

            x[2] = 0.0F;
            scale = fabsf(x[1]);
            if (scale == 0.0F) {
              b_c[1] = 1.0F;
              s[1] = 0.0F;
            } else if (nrmx == 0.0F) {
              b_c[1] = 0.0F;
              s[1] = 1.0F;
              nrmx = x[1];
            } else {
              t = nrmx + scale;
              nrmx /= t;
              scale = x[1] / t;
              absxk = rt_hypotf_snf(nrmx, fabsf(scale));
              b_c[1] = nrmx / absxk;
              nrmx /= nrmx;
              s[1] = nrmx * scale / absxk;
              nrmx *= absxk * t;
            }

            x[1] = 0.0F;
            t = fabsf(nrmx);
            scale = fabsf(x[0]);
            if (scale == 0.0F) {
              b_c[0] = 1.0F;
              s[0] = 0.0F;
            } else if (t == 0.0F) {
              b_c[0] = 0.0F;
              s[0] = 1.0F;
            } else {
              t += scale;
              nrmx /= t;
              scale = x[0] / t;
              t = fabsf(nrmx);
              absxk = rt_hypotf_snf(t, fabsf(scale));
              b_c[0] = t / absxk;
              s[0] = nrmx / t * scale / absxk;
            }

            x[0] = 0.0F;
            for (rtb_MathFunction_tmp = 0; rtb_MathFunction_tmp < 3;
                 rtb_MathFunction_tmp++) {
              for (rtb_X1_tmp = rtb_MathFunction_tmp + 1; rtb_X1_tmp >= 1;
                   rtb_X1_tmp--) {
                absxk = s[rtb_X1_tmp - 1];
                iAcol = (3 * rtb_MathFunction_tmp + rtb_X1_tmp) - 1;
                scale = rtb_Gain_i[iAcol];
                nrmx = b_c[rtb_X1_tmp - 1];
                t = x[rtb_MathFunction_tmp];
                rtb_Gain_i[iAcol] = nrmx * scale - absxk * t;
                x[rtb_MathFunction_tmp] = nrmx * t + absxk * scale;
              }
            }
          }
        }
      }

      /* End of MATLAB Function: '<S8>/updatePk' */

      /* Switch: '<S14>/Switch' incorporates:
       *  Constant: '<S14>/Constant'
       *  Constant: '<S14>/Constant1'
       *  Delay: '<S14>/last_valid_Current_state'
       *  Logic: '<S14>/Logical Operator'
       *  RelationalOperator: '<S14>/IsNaN'
       *  RelationalOperator: '<S14>/IsNaN1'
       *  RelationalOperator: '<S14>/Relational Operator'
       *  RelationalOperator: '<S14>/Relational Operator3'
       */
      if (rtIsNaNF(rtb_Switch_cu) || rtIsInfF(rtb_Switch_cu) || (rtb_Switch_cu <
           2.4) || (rtb_Switch_cu > 3.7)) {
        t = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_e;
      } else {
        t = rtb_Switch_cu;
      }

      /* End of Switch: '<S14>/Switch' */

      /* Sum: '<S7>/Sum' incorporates:
       *  Sum: '<S10>/Sum of Elements1'
       */
      rtb_Sum_i = t - rtb_Sum_i;

      /* Update for Delay: '<S12>/last_valid_Current_state' */
      rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_n1 = rtb_Merge;

      /* Update for Delay: '<S13>/last_valid_Current_state' */
      rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_a = rtb_Switch_a;

      /* Update for Delay: '<S9>/Delay' */
      rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad_p = false;

      /* Sum: '<S8>/Sum' incorporates:
       *  Product: '<S8>/Product3'
       *  Sum: '<S10>/Sum of Elements'
       */
      rtb_Merge = rtb_Sum_e[0] * rtb_Sum_i + rtb_SumofElements[0];

      /* Saturate: '<S7>/Saturation' */
      if (rtb_Merge > 1.0F) {
        rtb_Merge = 1.0F;
      } else if (rtb_Merge < 0.0F) {
        rtb_Merge = 0.0F;
      }

      b_c[0] = rtb_Merge;

      /* Update for Delay: '<S9>/Delay' incorporates:
       *  Saturate: '<S7>/Saturation'
       */
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[0] = rtb_Merge;

      /* Sum: '<S8>/Sum' incorporates:
       *  Product: '<S8>/Product3'
       *  Sum: '<S10>/Sum of Elements'
       */
      rtb_Merge = rtb_Sum_e[1] * rtb_Sum_i + rtb_SumofElements[1];

      /* Saturate: '<S7>/Saturation' */
      if (rtb_Merge > 1.0F) {
        rtb_Merge = 1.0F;
      } else if (rtb_Merge < 0.0F) {
        rtb_Merge = 0.0F;
      }

      /* Update for Delay: '<S9>/Delay' incorporates:
       *  Saturate: '<S7>/Saturation'
       */
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[1] = rtb_Merge;

      /* Sum: '<S8>/Sum' incorporates:
       *  Product: '<S8>/Product3'
       *  Sum: '<S10>/Sum of Elements'
       */
      rtb_Merge = rtb_Sum_e[2] * rtb_Sum_i + rtb_SumofElements[2];

      /* Saturate: '<S7>/Saturation' */
      if (rtb_Merge > 1.0F) {
        rtb_Merge = 1.0F;
      } else if (rtb_Merge < 0.0F) {
        rtb_Merge = 0.0F;
      }

      /* Update for Delay: '<S9>/Delay' incorporates:
       *  Saturate: '<S7>/Saturation'
       */
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE_p[2] = rtb_Merge;

      /* Update for UnitDelay: '<S7>/Unit Delay - P' */
      for (i = 0; i < 9; i++) {
        rtDW.CoreSubsys[ForEach_itr].UnitDelayP_DSTATE[i] = rtb_Gain_i[i];
      }

      /* End of Update for UnitDelay: '<S7>/Unit Delay - P' */

      /* Update for Delay: '<S14>/last_valid_Current_state' */
      rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_e = t;

      /* End of Outputs for SubSystem: '<S3>/UKF' */

      /* SignalConversion generated from: '<S3>/SOC_UKF' */
      rtb_Merge = b_c[0];

      /* End of Outputs for SubSystem: '<S1>/If Action Subsystem2' */
    } else {
      /* Outputs for IfAction SubSystem: '<S1>/If Action Subsystem1' incorporates:
       *  ActionPort: '<S2>/Action Port'
       */
      /* ForEachSliceAssignment generated from: '<S1>/cc//ukf' incorporates:
       *  Constant: '<S2>/Constant'
       *  SignalConversion generated from: '<S2>/CC'
       */
      rtY.ccukf[ForEach_itr] = 0.0;

      /* DiscreteIntegrator: '<S2>/Integrator' */
      if (rtDW.CoreSubsys[ForEach_itr].Integrator_IC_LOADING != 0) {
        rtDW.CoreSubsys[ForEach_itr].Integrator_DSTATE =
          rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE;
      }

      /* End of DiscreteIntegrator: '<S2>/Integrator' */

      /* Saturate: '<S2>/Saturation' */
      if (rtDW.CoreSubsys[ForEach_itr].Integrator_DSTATE > 1.0F) {
        rtb_Merge = 1.0F;
      } else if (rtDW.CoreSubsys[ForEach_itr].Integrator_DSTATE < 0.0F) {
        rtb_Merge = 0.0F;
      } else {
        rtb_Merge = rtDW.CoreSubsys[ForEach_itr].Integrator_DSTATE;
      }

      /* End of Saturate: '<S2>/Saturation' */

      /* Update for DiscreteIntegrator: '<S2>/Integrator' incorporates:
       *  Gain: '<S2>/Gain'
       */
      rtDW.CoreSubsys[ForEach_itr].Integrator_IC_LOADING = 0U;
      rtDW.CoreSubsys[ForEach_itr].Integrator_DSTATE += 9.92063519E-7F *
        rtb_Switch;

      /* End of Outputs for SubSystem: '<S1>/If Action Subsystem1' */
    }

    /* End of If: '<S1>/If' */

    /* Update for Delay: '<S1>/Delay' */
    rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad = false;
    rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE = rtb_Merge;

    /* Update for Delay: '<S5>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state = rtb_Switch;

    /* Update for Delay: '<S4>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_n = rtb_Switch_cu;

    /* Update for Delay: '<S6>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_h = rtb_Switch_p;

    /* ForEachSliceAssignment generated from: '<S1>/SOC' */
    rtY.SOC[ForEach_itr] = rtb_Merge;
  }

  /* End of Outputs for SubSystem: '<Root>/SOC_Hybride' */
}

/* Model initialize function */
void SOC_Hybride_initialize(void)
{
  {
    /* local scratch DWork variables */
    int32_T ForEach_itr;
    int32_T ForEach_itr_p;
    int32_T i;

    /* SystemInitialize for Iterator SubSystem: '<Root>/SOC_Hybride' */
    for (ForEach_itr = 0; ForEach_itr < 416; ForEach_itr++) {
      /* Start for If: '<S1>/If' */
      rtDW.CoreSubsys[ForEach_itr].If_ActiveSubsystem = -1;

      /* InitializeConditions for Delay: '<S1>/Delay' */
      rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad = true;

      /* SystemInitialize for IfAction SubSystem: '<S1>/If Action Subsystem2' */
      /* SystemInitialize for Atomic SubSystem: '<S3>/UKF' */
      /* InitializeConditions for Delay: '<S9>/Delay' */
      rtDW.CoreSubsys[ForEach_itr].bitsForTID0.icLoad_p = true;

      /* InitializeConditions for UnitDelay: '<S7>/Unit Delay - P' */
      for (i = 0; i < 9; i++) {
        rtDW.CoreSubsys[ForEach_itr].UnitDelayP_DSTATE[i] =
          rtConstP.UnitDelayP_InitialCondition[i];
      }

      /* End of InitializeConditions for UnitDelay: '<S7>/Unit Delay - P' */

      /* SystemInitialize for Iterator SubSystem: '<S10>/State function' */
      for (ForEach_itr_p = 0; ForEach_itr_p < 7; ForEach_itr_p++) {
        /* Start for Probe: '<S25>/Probe' */
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[ForEach_itr_p].Probe[0] = 1.0F;
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[ForEach_itr_p].Probe[1] = 0.0F;
      }

      /* End of SystemInitialize for SubSystem: '<S10>/State function' */
      /* End of SystemInitialize for SubSystem: '<S3>/UKF' */
      /* End of SystemInitialize for SubSystem: '<S1>/If Action Subsystem2' */

      /* SystemInitialize for IfAction SubSystem: '<S1>/If Action Subsystem1' */
      /* InitializeConditions for DiscreteIntegrator: '<S2>/Integrator' */
      rtDW.CoreSubsys[ForEach_itr].Integrator_IC_LOADING = 1U;

      /* End of SystemInitialize for SubSystem: '<S1>/If Action Subsystem1' */
    }

    /* End of SystemInitialize for SubSystem: '<Root>/SOC_Hybride' */
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
