/*
 * File: UKF_SOC_416.c
 *
 * Code generated for Simulink model 'UKF_SOC_416'.
 *
 * Model version                  : 1.20
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Thu May 29 00:01:43 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "UKF_SOC_416.h"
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
static real32_T xnrm2_i(int32_T n, const real32_T x[7], int32_T ix0);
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

/* Function for MATLAB Function: '<S6>/MATLAB Function' */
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

/* Function for MATLAB Function: '<S6>/MATLAB Function' */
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

/* Function for MATLAB Function: '<S6>/MATLAB Function' */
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

/* Function for MATLAB Function: '<S6>/MATLAB Function' */
static void qr(const real32_T A[27], real32_T b_Q[27], real32_T R[9])
{
  int32_T b_coltop;
  int32_T b_lastv;
  int32_T coltop;
  int32_T exitg1;
  int32_T ii;
  int32_T itau;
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
  for (itau = 0; itau < 3; itau++) {
    ii = itau * 9 + itau;
    atmp = b_Q[ii];
    b_lastv = ii + 2;
    tau[itau] = 0.0F;
    beta1 = xnrm2(8 - itau, b_Q, ii + 2);
    if (beta1 != 0.0F) {
      b_A = b_Q[ii];
      beta1 = rt_hypotf_snf(b_A, beta1);
      if (b_A >= 0.0F) {
        beta1 = -beta1;
      }

      if (fabsf(beta1) < 9.86076132E-32F) {
        knt = 0;
        b_coltop = (ii - itau) + 9;
        do {
          knt++;
          for (coltop = b_lastv; coltop <= b_coltop; coltop++) {
            b_Q[coltop - 1] *= 1.01412048E+31F;
          }

          beta1 *= 1.01412048E+31F;
          atmp *= 1.01412048E+31F;
        } while ((fabsf(beta1) < 9.86076132E-32F) && (knt < 20));

        beta1 = rt_hypotf_snf(atmp, xnrm2(8 - itau, b_Q, ii + 2));
        if (atmp >= 0.0F) {
          beta1 = -beta1;
        }

        tau[itau] = (beta1 - atmp) / beta1;
        atmp = 1.0F / (atmp - beta1);
        for (coltop = b_lastv; coltop <= b_coltop; coltop++) {
          b_Q[coltop - 1] *= atmp;
        }

        for (b_lastv = 0; b_lastv < knt; b_lastv++) {
          beta1 *= 9.86076132E-32F;
        }

        atmp = beta1;
      } else {
        tau[itau] = (beta1 - b_A) / beta1;
        atmp = 1.0F / (b_A - beta1);
        knt = (ii - itau) + 9;
        for (b_coltop = b_lastv; b_coltop <= knt; b_coltop++) {
          b_Q[b_coltop - 1] *= atmp;
        }

        atmp = beta1;
      }
    }

    b_Q[ii] = atmp;
    if (itau + 1 < 3) {
      b_Q[ii] = 1.0F;
      if (tau[itau] != 0.0F) {
        b_lastv = 9 - itau;
        knt = (ii - itau) + 8;
        while ((b_lastv > 0) && (b_Q[knt] == 0.0F)) {
          b_lastv--;
          knt--;
        }

        knt = 2 - itau;
        exitg2 = false;
        while ((!exitg2) && (knt > 0)) {
          b_coltop = ((knt - 1) * 9 + ii) + 9;
          coltop = b_coltop;
          do {
            exitg1 = 0;
            if (coltop + 1 <= b_coltop + b_lastv) {
              if (b_Q[coltop] != 0.0F) {
                exitg1 = 1;
              } else {
                coltop++;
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
        xgerc(b_lastv, knt, -tau[itau], ii + 1, work, b_Q, ii + 10);
      }

      b_Q[ii] = atmp;
    }
  }

  for (itau = 0; itau < 3; itau++) {
    for (ii = 0; ii <= itau; ii++) {
      R[ii + 3 * itau] = b_Q[9 * itau + ii];
    }

    for (ii = itau + 2; ii < 4; ii++) {
      R[(ii + 3 * itau) - 1] = 0.0F;
    }

    work[itau] = 0.0F;
  }

  for (ii = 2; ii >= 0; ii--) {
    b_lastv = (ii * 9 + ii) + 10;
    if (ii + 1 < 3) {
      b_Q[b_lastv - 10] = 1.0F;
      if (tau[ii] != 0.0F) {
        knt = 9 - ii;
        b_coltop = b_lastv - ii;
        while ((knt > 0) && (b_Q[b_coltop - 2] == 0.0F)) {
          knt--;
          b_coltop--;
        }

        b_coltop = 2 - ii;
        exitg2 = false;
        while ((!exitg2) && (b_coltop > 0)) {
          coltop = (b_coltop - 1) * 9 + b_lastv;
          itau = coltop;
          do {
            exitg1 = 0;
            if (itau <= (coltop + knt) - 1) {
              if (b_Q[itau - 1] != 0.0F) {
                exitg1 = 1;
              } else {
                itau++;
              }
            } else {
              b_coltop--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        knt = 0;
        b_coltop = 0;
      }

      if (knt > 0) {
        xgemv(knt, b_coltop, b_Q, b_lastv, b_Q, b_lastv - 9, work);
        xgerc(knt, b_coltop, -tau[ii], b_lastv - 9, work, b_Q, b_lastv);
      }
    }

    knt = b_lastv - ii;
    for (b_coltop = b_lastv - 8; b_coltop < knt; b_coltop++) {
      b_Q[b_coltop - 1] *= -tau[ii];
    }

    b_Q[b_lastv - 10] = 1.0F - tau[ii];
    for (knt = 0; knt < ii; knt++) {
      b_Q[(b_lastv - knt) - 11] = 0.0F;
    }
  }
}

/* Function for MATLAB Function: '<S6>/MATLAB Function' */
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

/* Function for MATLAB Function: '<S6>/updatePy' */
static real32_T xnrm2_i(int32_T n, const real32_T x[7], int32_T ix0)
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
void UKF_SOC_416_step(void)
{
  real_T b[49];
  real_T y[7];
  int32_T Assignment2_tmp;
  int32_T ForEach_itr;
  int32_T ForEach_itr_j;
  int32_T i;
  int32_T rtb_Gain_a_tmp;
  real32_T rtb_ImpAsg_InsertedFor_SOC_at_i[416];
  real32_T a__1[27];
  real32_T residual_0[27];
  real32_T residual[21];
  real32_T rtb_ImpAsg_InsertedFor_Wm_ixk1_[21];
  real32_T rtb_Gain_d[9];
  real32_T rtb_MathFunction[9];
  real32_T A[7];
  real32_T rtb_ImpAsg_InsertedFor_Wm_iy_i_[7];
  real32_T rtb_ImpAsg_InsertedFor_y_at_inp[7];
  real32_T b_c[3];
  real32_T rtb_Product5[3];
  real32_T rtb_Sum_d[3];
  real32_T rtb_SumofElements[3];
  real32_T s[3];
  real32_T x[3];
  real32_T absxk;
  real32_T b_c_0;
  real32_T rho;
  real32_T rtb_Gain;
  real32_T rtb_SumofElements1;
  real32_T rtb_Switch_m;
  real32_T s_0;
  real32_T scale;
  real32_T t;
  real32_T temp;
  boolean_T errorCondition;

  /* Outputs for Iterator SubSystem: '<Root>/UKF_SOC_416' incorporates:
   *  ForEach: '<S1>/For Each'
   */
  for (ForEach_itr = 0; ForEach_itr < 416; ForEach_itr++) {
    /* Outputs for Atomic SubSystem: '<S1>/SOC_Estimator' */
    /* Gain: '<S2>/Gain' incorporates:
     *  Inport: '<Root>/Current'
     */
    rtb_Gain = -rtU.Current;

    /* Outputs for Atomic SubSystem: '<S2>/UKF' */
    /* Switch: '<S8>/Switch' incorporates:
     *  Constant: '<S8>/Constant'
     *  Constant: '<S8>/Constant1'
     *  Delay: '<S8>/last_valid_Current_state'
     *  Gain: '<S2>/Gain'
     *  Inport: '<Root>/Current'
     *  Logic: '<S8>/Logical Operator'
     *  RelationalOperator: '<S8>/IsNaN'
     *  RelationalOperator: '<S8>/IsNaN1'
     *  RelationalOperator: '<S8>/Relational Operator'
     *  RelationalOperator: '<S8>/Relational Operator3'
     */
    if (rtIsNaNF(-rtU.Current) || rtIsInfF(-rtU.Current) || (-rtU.Current <
         -200.0F) || (-rtU.Current > 200.0F)) {
      rtb_Gain = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state;
    }

    /* End of Switch: '<S8>/Switch' */

    /* Switch: '<S10>/Switch' incorporates:
     *  Constant: '<S10>/Constant'
     *  Constant: '<S10>/Constant1'
     *  Delay: '<S10>/last_valid_Current_state'
     *  ForEachSliceSelector generated from: '<S1>/CellTemperature'
     *  Inport: '<Root>/CellTemperature'
     *  Logic: '<S10>/Logical Operator'
     *  RelationalOperator: '<S10>/IsNaN'
     *  RelationalOperator: '<S10>/IsNaN1'
     *  RelationalOperator: '<S10>/Relational Operator'
     *  RelationalOperator: '<S10>/Relational Operator3'
     */
    if (rtIsNaNF(rtU.CellTemperature[ForEach_itr]) || rtIsInfF
        (rtU.CellTemperature[ForEach_itr]) || (rtU.CellTemperature[ForEach_itr] <
         250.0F) || (rtU.CellTemperature[ForEach_itr] > 400.0F)) {
      rtb_Switch_m = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_b;
    } else {
      rtb_Switch_m = rtU.CellTemperature[ForEach_itr];
    }

    /* End of Switch: '<S10>/Switch' */

    /* Delay: '<S5>/Delay' incorporates:
     *  ForEachSliceSelector generated from: '<S1>/R00'
     *  ForEachSliceSelector generated from: '<S1>/SOC0'
     *  Inport: '<Root>/R00'
     *  Inport: '<Root>/SOC0'
     *  Reshape: '<S5>/Reshape'
     */
    if (rtDW.CoreSubsys[ForEach_itr].icLoad) {
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[0] = rtU.SOC0[ForEach_itr];
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[1] =
        rtConstB.CoreSubsys.Conversion;
      rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[2] = rtU.InitialR0[ForEach_itr];
    }

    /* Product: '<S7>/Matrix Multiply' incorporates:
     *  Delay: '<S5>/Delay'
     *  Math: '<S6>/Math Function'
     */
    for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
      rtb_MathFunction[3 * ForEach_itr_j] = rtDW.CoreSubsys[ForEach_itr].
        Delay_DSTATE[0];
      rtb_MathFunction[3 * ForEach_itr_j + 1] = rtDW.CoreSubsys[ForEach_itr].
        Delay_DSTATE[1];
      rtb_MathFunction[3 * ForEach_itr_j + 2] = rtDW.CoreSubsys[ForEach_itr].
        Delay_DSTATE[2];
    }

    /* End of Product: '<S7>/Matrix Multiply' */

    /* Gain: '<S7>/Gain' incorporates:
     *  UnitDelay: '<S3>/Unit Delay - P'
     */
    for (i = 0; i < 9; i++) {
      rtb_Gain_d[i] = 1.73205078F * rtDW.CoreSubsys[ForEach_itr].
        UnitDelayP_DSTATE[i];
    }

    /* End of Gain: '<S7>/Gain' */

    /* Assignment: '<S7>/Assignment2' incorporates:
     *  Assignment: '<S7>/Assignment'
     */
    memset(&rtDW.CoreSubsys[ForEach_itr].Assignment2[0], 0, 21U * sizeof
           (real32_T));
    for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
      /* Assignment: '<S7>/Assignment' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  Delay: '<S5>/Delay'
       */
      rtDW.CoreSubsys[ForEach_itr].Assignment2[ForEach_itr_j] =
        rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[ForEach_itr_j];

      /* Sum: '<S7>/Sum' incorporates:
       *  Gain: '<S7>/Gain'
       *  Math: '<S6>/Math Function'
       */
      rtb_SumofElements1 = rtb_MathFunction[3 * ForEach_itr_j];
      scale = rtb_Gain_d[3 * ForEach_itr_j];

      /* Assignment: '<S7>/Assignment1' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  Sum: '<S7>/Sum'
       */
      Assignment2_tmp = (ForEach_itr_j + 1) * 3;
      rtDW.CoreSubsys[ForEach_itr].Assignment2[Assignment2_tmp] =
        rtb_SumofElements1 + scale;

      /* Assignment: '<S7>/Assignment2' incorporates:
       *  Sum: '<S7>/Sum1'
       */
      i = (ForEach_itr_j + 4) * 3;
      rtDW.CoreSubsys[ForEach_itr].Assignment2[i] = rtb_SumofElements1 - scale;

      /* Sum: '<S7>/Sum' incorporates:
       *  Gain: '<S7>/Gain'
       *  Math: '<S6>/Math Function'
       */
      rtb_Gain_a_tmp = 3 * ForEach_itr_j + 1;
      rtb_SumofElements1 = rtb_MathFunction[rtb_Gain_a_tmp];
      scale = rtb_Gain_d[rtb_Gain_a_tmp];

      /* Assignment: '<S7>/Assignment1' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  Sum: '<S7>/Sum'
       */
      rtDW.CoreSubsys[ForEach_itr].Assignment2[Assignment2_tmp + 1] =
        rtb_SumofElements1 + scale;

      /* Assignment: '<S7>/Assignment2' incorporates:
       *  Sum: '<S7>/Sum1'
       */
      rtDW.CoreSubsys[ForEach_itr].Assignment2[i + 1] = rtb_SumofElements1 -
        scale;

      /* Sum: '<S7>/Sum' incorporates:
       *  Gain: '<S7>/Gain'
       *  Math: '<S6>/Math Function'
       */
      rtb_Gain_a_tmp = 3 * ForEach_itr_j + 2;
      rtb_SumofElements1 = rtb_MathFunction[rtb_Gain_a_tmp];
      scale = rtb_Gain_d[rtb_Gain_a_tmp];

      /* Assignment: '<S7>/Assignment1' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  Sum: '<S7>/Sum'
       */
      rtDW.CoreSubsys[ForEach_itr].Assignment2[Assignment2_tmp + 2] =
        rtb_SumofElements1 + scale;

      /* Assignment: '<S7>/Assignment2' incorporates:
       *  Sum: '<S7>/Sum1'
       */
      rtDW.CoreSubsys[ForEach_itr].Assignment2[i + 2] = rtb_SumofElements1 -
        scale;
    }

    /* Outputs for Iterator SubSystem: '<S6>/State function' incorporates:
     *  ForEach: '<S16>/For Each'
     */
    for (i = 0; i < 7; i++) {
      /* ForEachSliceSelector generated from: '<S16>/X' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  Lookup_n-D: '<S21>/C1'
       *  Lookup_n-D: '<S21>/R1'
       */
      rtb_SumofElements1 = rtDW.CoreSubsys[ForEach_itr].Assignment2[3 * i];

      /* Lookup_n-D: '<S21>/R1' incorporates:
       *  ForEachSliceSelector generated from: '<S16>/X'
       *  Switch: '<S10>/Switch'
       */
      t = look2_iflf_pbinlc(rtb_SumofElements1, rtb_Switch_m, rtConstP.pooled4,
                            rtConstP.pooled5, rtConstP.R1_tableData,
                            rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].
                            m_bpIndex, rtConstP.pooled8, 11U);

      /* Lookup_n-D: '<S21>/C1' incorporates:
       *  Switch: '<S10>/Switch'
       */
      temp = look2_iflf_pbinlc(rtb_SumofElements1, rtb_Switch_m,
        rtConstP.pooled4, rtConstP.pooled5, rtConstP.C1_tableData,
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].m_bpIndex_o,
        rtConstP.pooled8, 11U);

      /* Selector: '<S16>/Selector' incorporates:
       *  Constant: '<S16>/Constant'
       */
      s_0 = rtConstP.pooled3[i];

      /* Sum: '<S21>/Add' incorporates:
       *  Gain: '<S21>/Gain'
       *  Product: '<S21>/Product'
       */
      b_c_0 = -9.92063519E-7F * rtb_Gain * rtDW.CoreSubsys[ForEach_itr].
        CoreSubsys_p[i].Probe[0] + rtb_SumofElements1;

      /* ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i' incorporates:
       *  Product: '<S16>/Product'
       *  Sum: '<S21>/Add'
       */
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[3 * i] = s_0 * b_c_0;

      /* ForEachSliceAssignment generated from: '<S16>/xk1' incorporates:
       *  Sum: '<S21>/Add'
       */
      rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[3 * i] =
        b_c_0;

      /* Sum: '<S21>/Add' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i'
       *  ForEachSliceAssignment generated from: '<S16>/xk1'
       *  ForEachSliceSelector generated from: '<S16>/X'
       *  Product: '<S21>/Divide1'
       *  Product: '<S21>/Divide2'
       *  Product: '<S21>/Product'
       *  Product: '<S21>/Product1'
       *  Sum: '<S21>/Add1'
       */
      Assignment2_tmp = 3 * i + 1;
      rtb_SumofElements1 = rtDW.CoreSubsys[ForEach_itr]
        .Assignment2[Assignment2_tmp];
      b_c_0 = (rtb_Gain / temp - rtb_SumofElements1 / (t * temp)) *
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].Probe[0] +
        rtb_SumofElements1;

      /* ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i' incorporates:
       *  Product: '<S16>/Product'
       *  Sum: '<S21>/Add'
       */
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[Assignment2_tmp] = s_0 * b_c_0;

      /* ForEachSliceAssignment generated from: '<S16>/xk1' incorporates:
       *  Sum: '<S21>/Add'
       */
      rtDW.CoreSubsys[ForEach_itr]
        .ImpAsg_InsertedFor_xk1_at_inpor[Assignment2_tmp] = b_c_0;

      /* ForEachSliceSelector generated from: '<S16>/X' incorporates:
       *  ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i'
       *  ForEachSliceAssignment generated from: '<S16>/xk1'
       *  Sum: '<S21>/Add'
       */
      ForEach_itr_j = 3 * i + 2;

      /* Sum: '<S21>/Add' incorporates:
       *  Assignment: '<S7>/Assignment2'
       *  ForEachSliceSelector generated from: '<S16>/X'
       *  Product: '<S21>/Product'
       */
      b_c_0 = rtConstB.CoreSubsys.CoreSubsys_p.Conversion *
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].Probe[0] +
        rtDW.CoreSubsys[ForEach_itr].Assignment2[ForEach_itr_j];

      /* ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i' incorporates:
       *  Product: '<S16>/Product'
       *  Sum: '<S21>/Add'
       */
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[ForEach_itr_j] = s_0 * b_c_0;

      /* ForEachSliceAssignment generated from: '<S16>/xk1' incorporates:
       *  Sum: '<S21>/Add'
       */
      rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[ForEach_itr_j]
        = b_c_0;
    }

    /* End of Outputs for SubSystem: '<S6>/State function' */

    /* Sum: '<S6>/Sum of Elements' incorporates:
     *  ForEachSliceAssignment generated from: '<S16>/Wm_i*xk1_i'
     */
    for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
      temp = -0.0F;
      for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
        temp += rtb_ImpAsg_InsertedFor_Wm_ixk1_[rtb_Gain_a_tmp * 3 +
          ForEach_itr_j];
      }

      rtb_SumofElements[ForEach_itr_j] = temp;
    }

    /* End of Sum: '<S6>/Sum of Elements' */

    /* MATLAB Function: '<S6>/MATLAB Function' incorporates:
     *  ForEachSliceAssignment generated from: '<S16>/xk1'
     *  Sum: '<S6>/Sum of Elements'
     */
    rtb_SumofElements1 = rtb_SumofElements[0];
    t = rtb_SumofElements[1];
    temp = rtb_SumofElements[2];
    for (Assignment2_tmp = 0; Assignment2_tmp < 7; Assignment2_tmp++) {
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[3 * Assignment2_tmp] =
        rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[3 *
        Assignment2_tmp] - rtb_SumofElements1;
      ForEach_itr_j = 3 * Assignment2_tmp + 1;
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[ForEach_itr_j] =
        rtDW.CoreSubsys[ForEach_itr]
        .ImpAsg_InsertedFor_xk1_at_inpor[ForEach_itr_j] - t;
      ForEach_itr_j = 3 * Assignment2_tmp + 2;
      rtb_ImpAsg_InsertedFor_Wm_ixk1_[ForEach_itr_j] =
        rtDW.CoreSubsys[ForEach_itr]
        .ImpAsg_InsertedFor_xk1_at_inpor[ForEach_itr_j] - temp;
      y[Assignment2_tmp] = sqrt(fabs(rtConstP.pooled1[Assignment2_tmp]));
    }

    memset(&b[0], 0, 49U * sizeof(real_T));
    for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
      b[rtb_Gain_a_tmp + 7 * rtb_Gain_a_tmp] = y[rtb_Gain_a_tmp];
    }

    for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
      for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
        t = 0.0F;
        for (Assignment2_tmp = 0; Assignment2_tmp < 7; Assignment2_tmp++) {
          t += rtb_ImpAsg_InsertedFor_Wm_ixk1_[3 * Assignment2_tmp +
            ForEach_itr_j] * (real32_T)b[7 * rtb_Gain_a_tmp + Assignment2_tmp];
        }

        residual[ForEach_itr_j + 3 * rtb_Gain_a_tmp] = t;
      }

      for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 6; rtb_Gain_a_tmp++) {
        residual_0[rtb_Gain_a_tmp + 9 * ForEach_itr_j] = residual
          [(rtb_Gain_a_tmp + 1) * 3 + ForEach_itr_j];
      }

      residual_0[9 * ForEach_itr_j + 6] = (real32_T)
        rtConstP.MATLABFunction_Q[ForEach_itr_j];
      residual_0[9 * ForEach_itr_j + 7] = (real32_T)
        rtConstP.MATLABFunction_Q[ForEach_itr_j + 3];
      residual_0[9 * ForEach_itr_j + 8] = (real32_T)
        rtConstP.MATLABFunction_Q[ForEach_itr_j + 6];
    }

    qr(residual_0, a__1, rtb_Gain_d);
    for (Assignment2_tmp = 0; Assignment2_tmp < 3; Assignment2_tmp++) {
      if ((2 - Assignment2_tmp) - 1 >= 0) {
        memset(&rtb_Gain_d[(Assignment2_tmp << 2) + 1], 0, (uint32_T)(2 -
                Assignment2_tmp) * sizeof(real32_T));
      }

      b_c[Assignment2_tmp] = 0.0F;
      s[Assignment2_tmp] = 0.0F;
    }

    rotate(rtb_Gain_d[0], residual[0], &b_c[0], &s[0], &rtb_Gain_d[0]);
    for (i = 0; i < 2; i++) {
      t = residual[i + 1];
      for (Assignment2_tmp = 0; Assignment2_tmp <= i; Assignment2_tmp++) {
        s_0 = s[Assignment2_tmp];
        temp = s_0 * t;
        b_c_0 = b_c[Assignment2_tmp];
        rtb_Gain_a_tmp = (i + 1) * 3 + Assignment2_tmp;
        scale = rtb_Gain_d[rtb_Gain_a_tmp];
        t = b_c_0 * t - s_0 * scale;
        rtb_Gain_d[rtb_Gain_a_tmp] = b_c_0 * scale + temp;
      }

      ForEach_itr_j = ((i + 1) * 3 + i) + 1;
      rotate(rtb_Gain_d[ForEach_itr_j], t, &b_c[i + 1], &s[i + 1],
             &rtb_Gain_d[ForEach_itr_j]);
    }

    /* Outputs for Iterator SubSystem: '<S6>/Measurement function' incorporates:
     *  ForEach: '<S15>/For Each'
     */
    for (ForEach_itr_j = 0; ForEach_itr_j < 7; ForEach_itr_j++) {
      /* Lookup_n-D: '<S19>/OCV Table' incorporates:
       *  ForEachSliceAssignment generated from: '<S16>/xk1'
       *  ForEachSliceSelector generated from: '<S15>/X'
       *  Switch: '<S10>/Switch'
       */
      temp = look2_iflf_pbinlc(rtDW.CoreSubsys[ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[3 * ForEach_itr_j], rtb_Switch_m,
        rtConstP.pooled4, rtConstP.pooled5, rtConstP.OCVTable_tableData,
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys[ForEach_itr_j].m_bpIndex,
        rtConstP.pooled8, 11U);

      /* Sum: '<S19>/Add2' incorporates:
       *  ForEachSliceAssignment generated from: '<S16>/xk1'
       *  ForEachSliceSelector generated from: '<S15>/X'
       *  Product: '<S19>/Product2'
       */
      temp = (temp - rtDW.CoreSubsys[ForEach_itr].
              ImpAsg_InsertedFor_xk1_at_inpor[3 * ForEach_itr_j + 2] * rtb_Gain)
        - rtDW.CoreSubsys[ForEach_itr].ImpAsg_InsertedFor_xk1_at_inpor[3 *
        ForEach_itr_j + 1];

      /* ForEachSliceAssignment generated from: '<S15>/Wm_i*y_i' incorporates:
       *  Constant: '<S15>/Constant'
       *  Product: '<S15>/Product'
       *  Selector: '<S15>/Selector'
       */
      rtb_ImpAsg_InsertedFor_Wm_iy_i_[ForEach_itr_j] =
        rtConstP.pooled3[ForEach_itr_j] * temp;

      /* ForEachSliceAssignment generated from: '<S15>/y' */
      rtb_ImpAsg_InsertedFor_y_at_inp[ForEach_itr_j] = temp;
    }

    /* End of Outputs for SubSystem: '<S6>/Measurement function' */

    /* Sum: '<S6>/Sum of Elements1' incorporates:
     *  ForEachSliceAssignment generated from: '<S15>/Wm_i*y_i'
     */
    rtb_SumofElements1 = -0.0F;
    for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
      rtb_SumofElements1 += rtb_ImpAsg_InsertedFor_Wm_iy_i_[rtb_Gain_a_tmp];
    }

    /* End of Sum: '<S6>/Sum of Elements1' */

    /* MATLAB Function: '<S6>/updatePy' incorporates:
     *  ForEachSliceAssignment generated from: '<S15>/y'
     *  MATLAB Function: '<S6>/MATLAB Function'
     */
    for (Assignment2_tmp = 0; Assignment2_tmp < 7; Assignment2_tmp++) {
      rtb_ImpAsg_InsertedFor_Wm_iy_i_[Assignment2_tmp] =
        rtb_ImpAsg_InsertedFor_y_at_inp[Assignment2_tmp] - rtb_SumofElements1;
      y[Assignment2_tmp] = sqrt(fabs(rtConstP.pooled1[Assignment2_tmp]));
    }

    memset(&b[0], 0, 49U * sizeof(real_T));
    for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
      b[rtb_Gain_a_tmp + 7 * rtb_Gain_a_tmp] = y[rtb_Gain_a_tmp];
    }

    for (ForEach_itr_j = 0; ForEach_itr_j < 7; ForEach_itr_j++) {
      t = 0.0F;
      for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
        t += (real32_T)b[7 * ForEach_itr_j + rtb_Gain_a_tmp] *
          rtb_ImpAsg_InsertedFor_Wm_iy_i_[rtb_Gain_a_tmp];
      }

      rtb_ImpAsg_InsertedFor_y_at_inp[ForEach_itr_j] = t;
    }

    for (ForEach_itr_j = 0; ForEach_itr_j < 6; ForEach_itr_j++) {
      A[ForEach_itr_j] = rtb_ImpAsg_InsertedFor_y_at_inp[ForEach_itr_j + 1];
    }

    A[6] = 0.3F;
    t = A[0];
    temp = xnrm2_i(6, A, 2);
    if (temp != 0.0F) {
      temp = rt_hypotf_snf(A[0], temp);
      if (A[0] >= 0.0F) {
        temp = -temp;
      }

      if (fabsf(temp) < 9.86076132E-32F) {
        Assignment2_tmp = 0;
        do {
          Assignment2_tmp++;
          for (ForEach_itr_j = 0; ForEach_itr_j < 6; ForEach_itr_j++) {
            A[ForEach_itr_j + 1] *= 1.01412048E+31F;
          }

          temp *= 1.01412048E+31F;
          t *= 1.01412048E+31F;
        } while ((fabsf(temp) < 9.86076132E-32F) && (Assignment2_tmp < 20));

        temp = rt_hypotf_snf(t, xnrm2_i(6, A, 2));
        if (t >= 0.0F) {
          temp = -temp;
        }

        for (ForEach_itr_j = 0; ForEach_itr_j < Assignment2_tmp; ForEach_itr_j++)
        {
          temp *= 9.86076132E-32F;
        }

        t = temp;
      } else {
        t = temp;
      }
    }

    rotate(t, rtb_ImpAsg_InsertedFor_y_at_inp[0], &temp, &t, &scale);

    /* Math: '<S6>/Math Function' */
    for (i = 0; i < 7; i++) {
      rtb_MathFunction[i] = rtb_ImpAsg_InsertedFor_Wm_iy_i_[i];
    }

    /* End of Math: '<S6>/Math Function' */
    for (i = 0; i < 3; i++) {
      /* Product: '<S4>/Product1' */
      s_0 = 0.0F;
      for (ForEach_itr_j = 0; ForEach_itr_j < 7; ForEach_itr_j++) {
        /* Product: '<S6>/Product5' incorporates:
         *  Constant: '<S6>/Constant'
         */
        t = 0.0F;
        for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 7; rtb_Gain_a_tmp++) {
          t += rtb_ImpAsg_InsertedFor_Wm_ixk1_[3 * rtb_Gain_a_tmp + i] *
            rtConstP.Constant_Value_k[7 * ForEach_itr_j + rtb_Gain_a_tmp];
        }

        /* Product: '<S4>/Product1' incorporates:
         *  Product: '<S6>/Product1'
         *  Product: '<S6>/Product5'
         */
        s_0 += t * rtb_MathFunction[ForEach_itr_j];
      }

      /* Product: '<S4>/Product1' incorporates:
       *  MATLAB Function: '<S6>/updatePy'
       *  Product: '<S4>/Product6'
       *  Product: '<S6>/Product1'
       *  Sum: '<S4>/Sum'
       */
      t = s_0 / scale / scale;
      rtb_Sum_d[i] = t;

      /* Product: '<S4>/Product5' incorporates:
       *  MATLAB Function: '<S6>/updatePy'
       *  Sum: '<S4>/Sum'
       */
      rtb_Product5[i] = t * scale;
    }

    /* MATLAB Function: '<S4>/updatePk' incorporates:
     *  Product: '<S4>/Product5'
     */
    for (i = 0; i < 1; i++) {
      for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < 3; rtb_Gain_a_tmp++) {
        if ((2 - rtb_Gain_a_tmp) - 1 >= 0) {
          memset(&rtb_Gain_d[(rtb_Gain_a_tmp << 2) + 1], 0, (uint32_T)(2 -
                  rtb_Gain_a_tmp) * sizeof(real32_T));
        }
      }

      errorCondition = (rtb_Gain_d[0] == 0.0F);
      if (!errorCondition) {
        errorCondition = (rtb_Gain_d[4] == 0.0F);
      }

      if (!errorCondition) {
        errorCondition = (rtb_Gain_d[8] == 0.0F);
      }

      if (!errorCondition) {
        x[0] = rtb_Product5[0];
        x[1] = rtb_Product5[1];
        x[2] = rtb_Product5[2];
        for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
          Assignment2_tmp = 3 * ForEach_itr_j;
          temp = x[ForEach_itr_j];
          for (rtb_Gain_a_tmp = 0; rtb_Gain_a_tmp < ForEach_itr_j;
               rtb_Gain_a_tmp++) {
            temp -= rtb_Gain_d[rtb_Gain_a_tmp + Assignment2_tmp] *
              x[rtb_Gain_a_tmp];
          }

          x[ForEach_itr_j] = temp / rtb_Gain_d[ForEach_itr_j + Assignment2_tmp];
        }

        scale = 1.29246971E-26F;
        s_0 = fabsf(x[0]);
        if (s_0 > 1.29246971E-26F) {
          temp = 1.0F;
          scale = s_0;
        } else {
          t = s_0 / 1.29246971E-26F;
          temp = t * t;
        }

        b_c_0 = fabsf(x[1]);
        if (b_c_0 > scale) {
          t = scale / b_c_0;
          temp = temp * t * t + 1.0F;
          scale = b_c_0;
        } else {
          t = b_c_0 / scale;
          temp += t * t;
        }

        absxk = fabsf(x[2]);
        if (absxk > scale) {
          t = scale / absxk;
          temp = temp * t * t + 1.0F;
          scale = absxk;
        } else {
          t = absxk / scale;
          temp += t * t;
        }

        temp = scale * sqrtf(temp);
        if (!(temp >= 1.0F)) {
          scale = sqrtf(1.0F - temp * temp);
          if (absxk == 0.0F) {
            b_c[2] = 1.0F;
            s[2] = 0.0F;
          } else {
            t = scale + absxk;
            scale /= t;
            absxk = x[2] / t;
            rho = rt_hypotf_snf(scale, fabsf(absxk));
            b_c[2] = scale / rho;
            scale /= scale;
            s[2] = scale * absxk / rho;
            scale *= rho * t;
          }

          x[2] = 0.0F;
          if (b_c_0 == 0.0F) {
            b_c[1] = 1.0F;
            s[1] = 0.0F;
          } else if (scale == 0.0F) {
            b_c[1] = 0.0F;
            s[1] = 1.0F;
            scale = x[1];
          } else {
            t = scale + b_c_0;
            scale /= t;
            absxk = x[1] / t;
            rho = rt_hypotf_snf(scale, fabsf(absxk));
            b_c[1] = scale / rho;
            scale /= scale;
            s[1] = scale * absxk / rho;
            scale *= rho * t;
          }

          x[1] = 0.0F;
          temp = fabsf(scale);
          if (s_0 == 0.0F) {
            b_c[0] = 1.0F;
            s[0] = 0.0F;
          } else if (temp == 0.0F) {
            b_c[0] = 0.0F;
            s[0] = 1.0F;
          } else {
            t = temp + s_0;
            scale /= t;
            absxk = x[0] / t;
            temp = fabsf(scale);
            rho = rt_hypotf_snf(temp, fabsf(absxk));
            b_c[0] = temp / rho;
            s[0] = scale / temp * absxk / rho;
          }

          x[0] = 0.0F;
          for (ForEach_itr_j = 0; ForEach_itr_j < 3; ForEach_itr_j++) {
            for (Assignment2_tmp = ForEach_itr_j + 1; Assignment2_tmp >= 1;
                 Assignment2_tmp--) {
              s_0 = s[Assignment2_tmp - 1];
              rtb_Gain_a_tmp = (3 * ForEach_itr_j + Assignment2_tmp) - 1;
              scale = rtb_Gain_d[rtb_Gain_a_tmp];
              b_c_0 = b_c[Assignment2_tmp - 1];
              t = x[ForEach_itr_j];
              rtb_Gain_d[rtb_Gain_a_tmp] = b_c_0 * scale - s_0 * t;
              x[ForEach_itr_j] = b_c_0 * t + s_0 * scale;
            }
          }
        }
      }
    }

    /* End of MATLAB Function: '<S4>/updatePk' */

    /* Switch: '<S9>/Switch' incorporates:
     *  Constant: '<S9>/Constant'
     *  Constant: '<S9>/Constant1'
     *  Delay: '<S9>/last_valid_Current_state'
     *  ForEachSliceSelector generated from: '<S1>/CellVoltage'
     *  Inport: '<Root>/CellVoltage'
     *  Logic: '<S9>/Logical Operator'
     *  RelationalOperator: '<S9>/IsNaN'
     *  RelationalOperator: '<S9>/IsNaN1'
     *  RelationalOperator: '<S9>/Relational Operator'
     *  RelationalOperator: '<S9>/Relational Operator3'
     */
    if (rtIsNaNF(rtU.CellVoltage[ForEach_itr]) || rtIsInfF
        (rtU.CellVoltage[ForEach_itr]) || (rtU.CellVoltage[ForEach_itr] < 2.4) ||
        (rtU.CellVoltage[ForEach_itr] > 3.7)) {
      temp = rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_c;
    } else {
      temp = rtU.CellVoltage[ForEach_itr];
    }

    /* End of Switch: '<S9>/Switch' */

    /* Sum: '<S3>/Sum' */
    t = temp - rtb_SumofElements1;

    /* Update for Delay: '<S8>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state = rtb_Gain;

    /* Update for Delay: '<S10>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_b = rtb_Switch_m;

    /* Update for Delay: '<S5>/Delay' */
    rtDW.CoreSubsys[ForEach_itr].icLoad = false;

    /* Sum: '<S4>/Sum' incorporates:
     *  Product: '<S4>/Product3'
     *  Sum: '<S6>/Sum of Elements'
     */
    rtb_Gain = rtb_Sum_d[0] * t + rtb_SumofElements[0];

    /* Saturate: '<S3>/Saturation' */
    if (rtb_Gain > 1.0F) {
      rtb_Gain = 1.0F;
    } else if (rtb_Gain < 0.0F) {
      rtb_Gain = 0.0F;
    }

    b_c[0] = rtb_Gain;

    /* Update for Delay: '<S5>/Delay' incorporates:
     *  Saturate: '<S3>/Saturation'
     */
    rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[0] = rtb_Gain;

    /* Sum: '<S4>/Sum' incorporates:
     *  Product: '<S4>/Product3'
     *  Sum: '<S6>/Sum of Elements'
     */
    rtb_Gain = rtb_Sum_d[1] * t + rtb_SumofElements[1];

    /* Saturate: '<S3>/Saturation' */
    if (rtb_Gain > 1.0F) {
      rtb_Gain = 1.0F;
    } else if (rtb_Gain < 0.0F) {
      rtb_Gain = 0.0F;
    }

    /* Update for Delay: '<S5>/Delay' incorporates:
     *  Saturate: '<S3>/Saturation'
     */
    rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[1] = rtb_Gain;

    /* Sum: '<S4>/Sum' incorporates:
     *  Product: '<S4>/Product3'
     *  Sum: '<S6>/Sum of Elements'
     */
    rtb_Gain = rtb_Sum_d[2] * t + rtb_SumofElements[2];

    /* Saturate: '<S3>/Saturation' */
    if (rtb_Gain > 1.0F) {
      rtb_Gain = 1.0F;
    } else if (rtb_Gain < 0.0F) {
      rtb_Gain = 0.0F;
    }

    /* Update for Delay: '<S5>/Delay' incorporates:
     *  Saturate: '<S3>/Saturation'
     */
    rtDW.CoreSubsys[ForEach_itr].Delay_DSTATE[2] = rtb_Gain;

    /* Update for UnitDelay: '<S3>/Unit Delay - P' */
    for (i = 0; i < 9; i++) {
      rtDW.CoreSubsys[ForEach_itr].UnitDelayP_DSTATE[i] = rtb_Gain_d[i];
    }

    /* End of Update for UnitDelay: '<S3>/Unit Delay - P' */

    /* Update for Delay: '<S9>/last_valid_Current_state' */
    rtDW.CoreSubsys[ForEach_itr].last_valid_Current_state_c = temp;

    /* End of Outputs for SubSystem: '<S2>/UKF' */
    /* End of Outputs for SubSystem: '<S1>/SOC_Estimator' */

    /* ForEachSliceAssignment generated from: '<S1>/SOC' */
    rtb_ImpAsg_InsertedFor_SOC_at_i[ForEach_itr] = b_c[0];
  }

  /* End of Outputs for SubSystem: '<Root>/UKF_SOC_416' */

  /* Outport: '<Root>/SOC' */
  memcpy(&rtY.SOC[0], &rtb_ImpAsg_InsertedFor_SOC_at_i[0], 416U * sizeof
         (real32_T));
}

/* Model initialize function */
void UKF_SOC_416_initialize(void)
{
  {
    int32_T ForEach_itr;
    int32_T i;

    /* SystemInitialize for Iterator SubSystem: '<Root>/UKF_SOC_416' */
    for (ForEach_itr = 0; ForEach_itr < 416; ForEach_itr++) {
      /* SystemInitialize for Atomic SubSystem: '<S1>/SOC_Estimator' */
      /* SystemInitialize for Atomic SubSystem: '<S2>/UKF' */
      /* InitializeConditions for Delay: '<S5>/Delay' */
      rtDW.CoreSubsys[ForEach_itr].icLoad = true;

      /* InitializeConditions for UnitDelay: '<S3>/Unit Delay - P' */
      for (i = 0; i < 9; i++) {
        rtDW.CoreSubsys[ForEach_itr].UnitDelayP_DSTATE[i] =
          rtConstP.UnitDelayP_InitialCondition[i];
      }

      /* End of InitializeConditions for UnitDelay: '<S3>/Unit Delay - P' */

      /* SystemInitialize for Iterator SubSystem: '<S6>/State function' */
      for (i = 0; i < 7; i++) {
        /* Start for Probe: '<S21>/Probe' */
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].Probe[0] = 1.0F;
        rtDW.CoreSubsys[ForEach_itr].CoreSubsys_p[i].Probe[1] = 0.0F;
      }

      /* End of SystemInitialize for SubSystem: '<S6>/State function' */
      /* End of SystemInitialize for SubSystem: '<S2>/UKF' */
      /* End of SystemInitialize for SubSystem: '<S1>/SOC_Estimator' */
    }

    /* End of SystemInitialize for SubSystem: '<Root>/UKF_SOC_416' */
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
