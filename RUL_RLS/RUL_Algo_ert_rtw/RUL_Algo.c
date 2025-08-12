/*
 * File: RUL_Algo.c
 *
 * Code generated for Simulink model 'RUL_Algo'.
 *
 * Model version                  : 1.0
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Tue Aug 12 03:58:33 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "RUL_Algo.h"
#include "rtwtypes.h"
#include <math.h>
#include <string.h>
#include "zero_crossing_types.h"
#include "math.h"

/* Block signals and states (default storage) */
DW rtDW;

/* Previous zero-crossings (trigger) states */
PrevZCX rtPrevZCX;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;
extern real32_T rt_hypotf_snf(real32_T u0, real32_T u1);

/* Forward declaration for local functions */
static real32_T xnrm2(int32_T n, const real32_T x[4], int32_T ix0);
static real32_T qrFactor(const real32_T A[3], const real32_T S[9], real32_T Ns);
static void trisolve(real32_T A, real32_T B_1[3]);
static real32_T xnrm2_o(int32_T n, const real32_T x[12], int32_T ix0);
static void xgemv(int32_T m, int32_T n, const real32_T A[12], int32_T ia0, const
                  real32_T x[12], int32_T ix0, real32_T y[3]);
static void xgerc(int32_T m, int32_T n, real32_T alpha1, int32_T ix0, const
                  real32_T y[3], real32_T A[12], int32_T ia0);
static void sqrtMeasurementUpdate(real32_T L[9], const real32_T H[3], real32_T
  a0, real32_T K[3]);
static void SystemCore_setup(dsp_simulink_MovingAverage *obj);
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

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static real32_T xnrm2(int32_T n, const real32_T x[4], int32_T ix0)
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

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static real32_T qrFactor(const real32_T A[3], const real32_T S[9], real32_T Ns)
{
  int32_T aoffset;
  int32_T i;
  real32_T b_A[4];
  real32_T A_0;
  real32_T A_1;
  real32_T b_S;
  real32_T s;
  s = A[1];
  A_0 = A[0];
  A_1 = A[2];
  for (i = 0; i < 3; i++) {
    aoffset = i * 3;
    b_A[i] = (S[aoffset + 1] * s + S[aoffset] * A_0) + S[aoffset + 2] * A_1;
  }

  b_A[3] = Ns;
  b_S = b_A[0];
  s = xnrm2(3, b_A, 2);
  if (s != 0.0F) {
    s = rt_hypotf_snf(b_A[0], s);
    if (b_A[0] >= 0.0F) {
      s = -s;
    }

    if (fabsf(s) < 9.86076132E-32F) {
      aoffset = 0;
      do {
        aoffset++;
        b_A[1] *= 1.01412048E+31F;
        b_A[2] *= 1.01412048E+31F;
        b_A[3] *= 1.01412048E+31F;
        s *= 1.01412048E+31F;
        b_S *= 1.01412048E+31F;
      } while ((fabsf(s) < 9.86076132E-32F) && (aoffset < 20));

      s = rt_hypotf_snf(b_S, xnrm2(3, b_A, 2));
      if (b_S >= 0.0F) {
        s = -s;
      }

      for (i = 0; i < aoffset; i++) {
        s *= 9.86076132E-32F;
      }

      b_S = s;
    } else {
      b_S = s;
    }
  }

  return b_S;
}

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static void trisolve(real32_T A, real32_T B_1[3])
{
  if (B_1[0] != 0.0F) {
    B_1[0] /= A;
  }

  if (B_1[1] != 0.0F) {
    B_1[1] /= A;
  }

  if (B_1[2] != 0.0F) {
    B_1[2] /= A;
  }
}

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static real32_T xnrm2_o(int32_T n, const real32_T x[12], int32_T ix0)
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

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static void xgemv(int32_T m, int32_T n, const real32_T A[12], int32_T ia0, const
                  real32_T x[12], int32_T ix0, real32_T y[3])
{
  int32_T b_iy;
  int32_T ia;
  if ((m != 0) && (n != 0)) {
    int32_T b;
    if (n - 1 >= 0) {
      memset(&y[0], 0, (uint32_T)n * sizeof(real32_T));
    }

    b = ((n - 1) << 2) + ia0;
    for (b_iy = ia0; b_iy <= b; b_iy += 4) {
      int32_T d;
      real32_T c;
      c = 0.0F;
      d = (b_iy + m) - 1;
      for (ia = b_iy; ia <= d; ia++) {
        c += x[((ix0 + ia) - b_iy) - 1] * A[ia - 1];
      }

      ia = (b_iy - ia0) >> 2;
      y[ia] += c;
    }
  }
}

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static void xgerc(int32_T m, int32_T n, real32_T alpha1, int32_T ix0, const
                  real32_T y[3], real32_T A[12], int32_T ia0)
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

      jA += 4;
    }
  }
}

/* Function for MATLAB Function: '<S1>/RUL_Algo' */
static void sqrtMeasurementUpdate(real32_T L[9], const real32_T H[3], real32_T
  a0, real32_T K[3])
{
  int32_T aoffset;
  int32_T b_i;
  int32_T coffset;
  int32_T d_tmp;
  int32_T exitg1;
  int32_T ii;
  int32_T lastv;
  real32_T c_A[12];
  real32_T A[9];
  real32_T y[9];
  real32_T B_0[3];
  real32_T Pxy[3];
  real32_T H_0;
  real32_T K_idx_1;
  real32_T Pxy_0;
  real32_T Sy;
  real32_T prodVal;
  boolean_T exitg2;
  for (b_i = 0; b_i < 3; b_i++) {
    Pxy_0 = 0.0F;
    for (ii = 0; ii < 3; ii++) {
      Sy = (L[b_i + 3] * L[ii + 3] + L[b_i] * L[ii]) + L[b_i + 6] * L[ii + 6];
      if (rtIsInfF(Sy)) {
        if (rtIsNaNF(Sy)) {
          Sy = (rtNaNF);
        } else if (Sy < 0.0F) {
          Sy = -1.0F;
        } else {
          Sy = (real32_T)(Sy > 0.0F);
        }

        Sy *= 3.402823466E+38F;
      }

      prodVal = Sy * H[ii];
      if (rtIsInfF(prodVal)) {
        if (rtIsNaNF(prodVal)) {
          Sy = (rtNaNF);
        } else if (prodVal < 0.0F) {
          Sy = -1.0F;
        } else {
          Sy = (real32_T)(prodVal > 0.0F);
        }

        prodVal = Sy * 3.402823466E+38F;
      }

      prodVal += Pxy_0;
      if (rtIsInfF(prodVal)) {
        if (rtIsNaNF(prodVal)) {
          Sy = (rtNaNF);
        } else if (prodVal < 0.0F) {
          Sy = -1.0F;
        } else {
          Sy = (real32_T)(prodVal > 0.0F);
        }

        prodVal = Sy * 3.402823466E+38F;
      }

      Pxy_0 = prodVal;
    }

    Pxy[b_i] = Pxy_0;
  }

  prodVal = sqrtf(a0);
  Sy = qrFactor(H, L, prodVal);
  B_0[0] = Pxy[0];
  B_0[1] = Pxy[1];
  B_0[2] = Pxy[2];
  trisolve(Sy, B_0);
  K[0] = B_0[0];
  K[1] = B_0[1];
  K[2] = B_0[2];
  trisolve(Sy, K);
  Sy = K[0];
  if (rtIsInfF(K[0])) {
    if (rtIsNaNF(K[0])) {
      Sy = (rtNaNF);
    } else if (K[0] < 0.0F) {
      Sy = -1.0F;
    } else {
      Sy = (real32_T)(K[0] > 0.0F);
    }

    Sy *= 3.402823466E+38F;
    K[0] = Sy;
  }

  Pxy_0 = -Sy;
  Sy = K[1];
  if (rtIsInfF(K[1])) {
    if (rtIsNaNF(K[1])) {
      Sy = (rtNaNF);
    } else if (K[1] < 0.0F) {
      Sy = -1.0F;
    } else {
      Sy = (real32_T)(K[1] > 0.0F);
    }

    Sy *= 3.402823466E+38F;
    K[1] = Sy;
  }

  K_idx_1 = -Sy;
  Sy = K[2];
  if (rtIsInfF(K[2])) {
    if (rtIsNaNF(K[2])) {
      Sy = (rtNaNF);
    } else if (K[2] < 0.0F) {
      Sy = -1.0F;
    } else {
      Sy = (real32_T)(K[2] > 0.0F);
    }

    Sy *= 3.402823466E+38F;
    K[2] = Sy;
  }

  for (b_i = 0; b_i < 3; b_i++) {
    H_0 = H[b_i];
    A[3 * b_i] = Pxy_0 * H_0;
    A[3 * b_i + 1] = K_idx_1 * H_0;
    A[3 * b_i + 2] = -Sy * H_0;
  }

  A[0]++;
  A[4]++;
  A[8]++;
  for (b_i = 0; b_i < 3; b_i++) {
    coffset = b_i * 3;
    Sy = A[b_i + 3];
    Pxy_0 = A[b_i];
    K_idx_1 = A[b_i + 6];
    for (ii = 0; ii < 3; ii++) {
      aoffset = ii * 3;
      y[coffset + ii] = (L[aoffset + 1] * Sy + L[aoffset] * Pxy_0) + L[aoffset +
        2] * K_idx_1;
    }
  }

  for (ii = 0; ii < 3; ii++) {
    b_i = ii << 2;
    c_A[b_i] = y[3 * ii];
    c_A[b_i + 1] = y[3 * ii + 1];
    c_A[b_i + 2] = y[3 * ii + 2];
    c_A[b_i + 3] = K[ii] * prodVal;
    Pxy[ii] = 0.0F;
  }

  for (b_i = 0; b_i < 3; b_i++) {
    ii = (b_i << 2) + b_i;
    Sy = c_A[ii];
    lastv = ii + 2;
    B_0[b_i] = 0.0F;
    prodVal = xnrm2_o(3 - b_i, c_A, ii + 2);
    if (prodVal != 0.0F) {
      Pxy_0 = c_A[ii];
      prodVal = rt_hypotf_snf(Pxy_0, prodVal);
      if (Pxy_0 >= 0.0F) {
        prodVal = -prodVal;
      }

      if (fabsf(prodVal) < 9.86076132E-32F) {
        coffset = 0;
        d_tmp = (ii - b_i) + 4;
        do {
          coffset++;
          for (aoffset = lastv; aoffset <= d_tmp; aoffset++) {
            c_A[aoffset - 1] *= 1.01412048E+31F;
          }

          prodVal *= 1.01412048E+31F;
          Sy *= 1.01412048E+31F;
        } while ((fabsf(prodVal) < 9.86076132E-32F) && (coffset < 20));

        prodVal = rt_hypotf_snf(Sy, xnrm2_o(3 - b_i, c_A, ii + 2));
        if (Sy >= 0.0F) {
          prodVal = -prodVal;
        }

        B_0[b_i] = (prodVal - Sy) / prodVal;
        Sy = 1.0F / (Sy - prodVal);
        for (aoffset = lastv; aoffset <= d_tmp; aoffset++) {
          c_A[aoffset - 1] *= Sy;
        }

        for (lastv = 0; lastv < coffset; lastv++) {
          prodVal *= 9.86076132E-32F;
        }

        Sy = prodVal;
      } else {
        B_0[b_i] = (prodVal - Pxy_0) / prodVal;
        Sy = 1.0F / (Pxy_0 - prodVal);
        aoffset = (ii - b_i) + 4;
        for (coffset = lastv; coffset <= aoffset; coffset++) {
          c_A[coffset - 1] *= Sy;
        }

        Sy = prodVal;
      }
    }

    c_A[ii] = Sy;
    if (b_i + 1 < 3) {
      c_A[ii] = 1.0F;
      if (B_0[b_i] != 0.0F) {
        lastv = 4 - b_i;
        coffset = (ii - b_i) + 3;
        while ((lastv > 0) && (c_A[coffset] == 0.0F)) {
          lastv--;
          coffset--;
        }

        coffset = 2 - b_i;
        exitg2 = false;
        while ((!exitg2) && (coffset > 0)) {
          aoffset = (((coffset - 1) << 2) + ii) + 4;
          d_tmp = aoffset;
          do {
            exitg1 = 0;
            if (d_tmp + 1 <= aoffset + lastv) {
              if (c_A[d_tmp] != 0.0F) {
                exitg1 = 1;
              } else {
                d_tmp++;
              }
            } else {
              coffset--;
              exitg1 = 2;
            }
          } while (exitg1 == 0);

          if (exitg1 == 1) {
            exitg2 = true;
          }
        }
      } else {
        lastv = 0;
        coffset = 0;
      }

      if (lastv > 0) {
        xgemv(lastv, coffset, c_A, ii + 5, c_A, ii + 1, Pxy);
        xgerc(lastv, coffset, -B_0[b_i], ii + 1, Pxy, c_A, ii + 5);
      }

      c_A[ii] = Sy;
    }
  }

  for (b_i = 0; b_i < 3; b_i++) {
    for (ii = 0; ii <= b_i; ii++) {
      A[ii + 3 * b_i] = c_A[(b_i << 2) + ii];
    }

    for (ii = b_i + 2; ii < 4; ii++) {
      A[(ii + 3 * b_i) - 1] = 0.0F;
    }
  }

  for (ii = 0; ii < 3; ii++) {
    Sy = A[ii];
    L[3 * ii] = Sy;
    prodVal = A[ii + 3];
    b_i = 3 * ii + 1;
    L[b_i] = prodVal;
    Pxy_0 = A[ii + 6];
    coffset = 3 * ii + 2;
    L[coffset] = Pxy_0;
    if (rtIsInfF(Sy)) {
      if (rtIsNaNF(Sy)) {
        Sy = (rtNaNF);
      } else if (Sy < 0.0F) {
        Sy = -1.0F;
      } else {
        Sy = (real32_T)(Sy > 0.0F);
      }

      L[3 * ii] = Sy * 3.402823466E+38F;
    }

    if (rtIsInfF(prodVal)) {
      if (rtIsNaNF(prodVal)) {
        Sy = (rtNaNF);
      } else if (prodVal < 0.0F) {
        Sy = -1.0F;
      } else {
        Sy = (real32_T)(prodVal > 0.0F);
      }

      L[b_i] = Sy * 3.402823466E+38F;
    }

    if (rtIsInfF(Pxy_0)) {
      if (rtIsNaNF(Pxy_0)) {
        Sy = (rtNaNF);
      } else if (Pxy_0 < 0.0F) {
        Sy = -1.0F;
      } else {
        Sy = (real32_T)(Pxy_0 > 0.0F);
      }

      L[coffset] = Sy * 3.402823466E+38F;
    }
  }
}

static void SystemCore_setup(dsp_simulink_MovingAverage *obj)
{
  int32_T i;
  obj->isInitialized = 1;

  /* Start for MATLABSystem: '<S5>/Moving Average' */
  obj->NumChannels = 1;
  obj->FrameLength = 1;
  obj->pCumSum = 0.0F;
  for (i = 0; i < 9; i++) {
    /* Start for MATLABSystem: '<S5>/Moving Average' */
    obj->pCumSumRev[i] = 0.0F;
  }

  /* Start for MATLABSystem: '<S5>/Moving Average' */
  obj->pCumRevIndex = 1.0F;
  obj->pModValueRev = 0.0F;
  obj->isSetupComplete = true;
  obj->TunablePropsChanged = false;
}

/* Model step function */
void RUL_Algo_step(void)
{
  real_T tmp;
  int32_T b_kk2;
  int32_T csumrev_tmp;
  int32_T i;
  real32_T csumrev[9];
  real32_T H[3];
  real32_T a[3];
  real32_T x[3];
  real32_T csum;
  real32_T cumRevIndex;
  real32_T rtb_Switch1;
  real32_T sqrtFF;
  boolean_T rtb_RelationalOperator;

  /* MATLAB Function: '<S1>/RUL_Algo' incorporates:
   *  Inport: '<Root>/Cycle_meas'
   *  Inport: '<Root>/Degradation_meas'
   *  Inport: '<Root>/FORGETTING_FACTOR_IN'
   */
  if (!rtDW.rls_estimator_not_empty) {
    rtDW.rls_estimator.Estimator_ = &rtDW.rls_estimator._pobj0;
    rtDW.rls_estimator.InitialParameters_[0] = 0.0F;
    rtDW.rls_estimator.InitialParameters_[1] = 0.0F;
    rtDW.rls_estimator.InitialParameters_[2] = 0.0F;
    for (i = 0; i < 9; i++) {
      csumrev[i] = 0.0F;
    }

    csumrev[0] = 100.0F;
    csumrev[4] = 100.0F;
    csumrev[8] = 100.0F;
    rtDW.rls_estimator.EnableAdaptation = true;
    rtDW.rls_estimator.isInitialized = 1;
    rtDW.rls_estimator.Parameters_[0] = rtDW.rls_estimator.InitialParameters_[0];
    rtDW.rls_estimator.Parameters_[1] = rtDW.rls_estimator.InitialParameters_[1];
    rtDW.rls_estimator.Parameters_[2] = rtDW.rls_estimator.InitialParameters_[2];
    H[0] = rtDW.rls_estimator.Parameters_[0];
    H[1] = rtDW.rls_estimator.Parameters_[1];
    H[2] = rtDW.rls_estimator.Parameters_[2];
    rtDW.rls_estimator.Parameters_[0] = H[0];
    rtDW.rls_estimator.Parameters_[1] = H[1];
    rtDW.rls_estimator.Parameters_[2] = H[2];
    for (i = 0; i < 9; i++) {
      rtDW.rls_estimator.InitialParameterCovariance_[i] = csumrev[i];
      rtDW.rls_estimator.ParameterCovariance_[i] =
        rtDW.rls_estimator.InitialParameterCovariance_[i];
      sqrtFF = rtDW.rls_estimator.ParameterCovariance_[i];
      csumrev[i] = sqrtFF;
      rtDW.rls_estimator.ParameterCovariance_[i] = sqrtFF;
    }

    rtDW.rls_estimator_not_empty = true;
  }

  rtDW.rls_estimator.ForgettingFactor_ = rtU.FORGETTING_FACTOR_IN;
  H[0] = rtU.Degradation_meas * rtU.Degradation_meas;
  H[1] = rtU.Degradation_meas;
  H[2] = 1.0F;
  sqrtFF = rtDW.rls_estimator.ForgettingFactor_;
  x[0] = rtDW.rls_estimator.Parameters_[0];
  x[1] = rtDW.rls_estimator.Parameters_[1];
  x[2] = rtDW.rls_estimator.Parameters_[2];
  for (i = 0; i < 9; i++) {
    csumrev[i] = rtDW.rls_estimator.ParameterCovariance_[i];
  }

  rtb_RelationalOperator = rtDW.rls_estimator.EnableAdaptation;
  rtDW.rls_estimator.Estimator_->DataIterator.IteratorPosition = 1;
  tmp = (real_T)rtDW.rls_estimator.Estimator_->DataIterator.IteratorPosition +
    1.0;
  if (tmp < 2.147483648E+9) {
    i = (int32_T)tmp;
  } else {
    i = MAX_int32_T;
  }

  if (i <= 2) {
    rtDW.rls_estimator.Estimator_->DataIterator.IteratorPosition = i;
  } else {
    rtDW.rls_estimator.Estimator_->DataIterator.IteratorPosition = 2;
  }

  rtb_Switch1 = rtU.Cycle_meas - ((H[0] * x[0] + rtU.Degradation_meas * x[1]) +
    x[2]);
  if (rtb_RelationalOperator) {
    sqrtMeasurementUpdate(csumrev, H, sqrtFF, a);
    sqrtFF = sqrtf(sqrtFF);
    for (i = 0; i < 3; i++) {
      for (b_kk2 = 0; b_kk2 <= i; b_kk2++) {
        csumrev_tmp = (((2 - i) * 3 + b_kk2) - i) + 2;
        csumrev[csumrev_tmp] /= sqrtFF;
      }
    }

    for (i = 0; i < 3; i++) {
      sqrtFF = csumrev[i];
      if (rtIsInfF(sqrtFF)) {
        if (rtIsNaNF(sqrtFF)) {
          sqrtFF = (rtNaNF);
        } else if (sqrtFF < 0.0F) {
          sqrtFF = -1.0F;
        } else {
          sqrtFF = (real32_T)(sqrtFF > 0.0F);
        }

        csumrev[i] = sqrtFF * 3.402823466E+38F;
      }

      sqrtFF = csumrev[i + 3];
      if (rtIsInfF(sqrtFF)) {
        if (rtIsNaNF(sqrtFF)) {
          sqrtFF = (rtNaNF);
        } else if (sqrtFF < 0.0F) {
          sqrtFF = -1.0F;
        } else {
          sqrtFF = (real32_T)(sqrtFF > 0.0F);
        }

        csumrev[i + 3] = sqrtFF * 3.402823466E+38F;
      }

      sqrtFF = csumrev[i + 6];
      if (rtIsInfF(sqrtFF)) {
        if (rtIsNaNF(sqrtFF)) {
          sqrtFF = (rtNaNF);
        } else if (sqrtFF < 0.0F) {
          sqrtFF = -1.0F;
        } else {
          sqrtFF = (real32_T)(sqrtFF > 0.0F);
        }

        csumrev[i + 6] = sqrtFF * 3.402823466E+38F;
      }

      x[i] += a[i] * rtb_Switch1;
    }
  }

  rtDW.rls_estimator.Parameters_[0] = x[0];
  rtDW.rls_estimator.Parameters_[1] = x[1];
  rtDW.rls_estimator.Parameters_[2] = x[2];
  for (i = 0; i < 9; i++) {
    rtDW.rls_estimator.ParameterCovariance_[i] = csumrev[i];
  }

  H[0] = rtDW.rls_estimator.Parameters_[0];
  H[1] = rtDW.rls_estimator.Parameters_[1];
  H[2] = rtDW.rls_estimator.Parameters_[2];

  /* RelationalOperator: '<S8>/Relational Operator' incorporates:
   *  Constant: '<S8>/Constant'
   *  DataTypeConversion: '<S8>/Data Type Conversion'
   *  Inport: '<Root>/Cycle_meas'
   *  Sum: '<S8>/Add'
   *  UnitDelay: '<S8>/Unit Delay'
   */
  rtb_RelationalOperator = ((real32_T)(uint32_T)rtU.Cycle_meas - (real32_T)
    rtDW.UnitDelay_DSTATE_b == 1.0F);

  /* Outputs for Triggered SubSystem: '<S9>/ ' incorporates:
   *  TriggerPort: '<S10>/Trigger'
   */
  if (rtb_RelationalOperator && (rtPrevZCX._Trig_ZCE != POS_ZCSIG)) {
    /* Sum: '<S10>/Add' incorporates:
     *  Constant: '<S10>/Constant'
     *  Delay: '<S9>/Delay'
     */
    rtDW.Add = rtDW.Delay_DSTATE - 1.0F;
  }

  rtPrevZCX._Trig_ZCE = rtb_RelationalOperator;

  /* End of Outputs for SubSystem: '<S9>/ ' */

  /* Switch: '<S4>/Switch' incorporates:
   *  Constant: '<S6>/Constant'
   *  Inport: '<Root>/Cycle_meas'
   *  Inport: '<Root>/DEGRADATION_EOL_IN'
   *  Inport: '<Root>/INIT_RUL'
   *  MATLAB Function: '<S1>/RUL_Algo'
   *  RelationalOperator: '<S6>/Compare'
   *  Sum: '<S9>/Add'
   */
  if (rtU.Cycle_meas > 100.0F) {
    rtb_Switch1 = ((rtU.DEGRADATION_EOL_IN * rtU.DEGRADATION_EOL_IN * H[0] +
                    rtU.DEGRADATION_EOL_IN * H[1]) + H[2]) - rtU.Cycle_meas;
  } else {
    rtb_Switch1 = rtDW.Add + rtU.INIT_RUL;
  }

  /* End of Switch: '<S4>/Switch' */

  /* Switch: '<S4>/Switch1' incorporates:
   *  Constant: '<S4>/Constant'
   *  Constant: '<S7>/Constant'
   *  RelationalOperator: '<S7>/Compare'
   */
  if (!(rtb_Switch1 > 0.0F)) {
    rtb_Switch1 = -1.0F;
  }

  /* End of Switch: '<S4>/Switch1' */

  /* Outport: '<Root>/RUL_predicted' */
  rtY.RUL_predicted = rtb_Switch1;

  /* RelationalOperator: '<S2>/Relational Operator' incorporates:
   *  Constant: '<S2>/Constant1'
   *  DataTypeConversion: '<S2>/Data Type Conversion'
   *  Inport: '<Root>/Cycle_meas'
   *  Sum: '<S2>/Add1'
   *  UnitDelay: '<S2>/Unit Delay1'
   */
  rtb_RelationalOperator = ((real32_T)(uint32_T)rtU.Cycle_meas - (real32_T)
    rtDW.UnitDelay1_DSTATE == 1.0F);

  /* Outputs for Enabled SubSystem: '<S2>/Subsystem' incorporates:
   *  EnablePort: '<S5>/Enable'
   */
  if (rtb_RelationalOperator) {
    /* MATLABSystem: '<S5>/Moving Average' */
    if (rtDW.obj.TunablePropsChanged) {
      rtDW.obj.TunablePropsChanged = false;
    }

    for (i = 0; i < 9; i++) {
      csumrev[i] = rtDW.obj.pCumSumRev[i];
    }

    sqrtFF = 0.0F;

    /* MATLABSystem: '<S5>/Moving Average' */
    rtDW.MovingAverage = 0.0F;

    /* MATLABSystem: '<S5>/Moving Average' incorporates:
     *  UnitDelay: '<S2>/Unit Delay2'
     */
    csum = rtDW.obj.pCumSum + rtDW.UnitDelay2_DSTATE;
    if (rtDW.obj.pModValueRev == 0.0F) {
      sqrtFF = rtDW.obj.pCumSumRev[(int32_T)rtDW.obj.pCumRevIndex - 1] + csum;
    }

    csumrev[(int32_T)rtDW.obj.pCumRevIndex - 1] = rtDW.UnitDelay2_DSTATE;
    if (rtDW.obj.pCumRevIndex != 9.0F) {
      cumRevIndex = rtDW.obj.pCumRevIndex + 1.0F;
    } else {
      cumRevIndex = 1.0F;
      csum = 0.0F;
      for (i = 7; i >= 0; i--) {
        csumrev[i] += csumrev[i + 1];
      }
    }

    if (rtDW.obj.pModValueRev == 0.0F) {
      /* MATLABSystem: '<S5>/Moving Average' */
      rtDW.MovingAverage = sqrtFF / 10.0F;
    }

    rtDW.obj.pCumSum = csum;
    for (i = 0; i < 9; i++) {
      rtDW.obj.pCumSumRev[i] = csumrev[i];
    }

    rtDW.obj.pCumRevIndex = cumRevIndex;
    if (rtDW.obj.pModValueRev > 0.0F) {
      rtDW.obj.pModValueRev--;
    } else {
      rtDW.obj.pModValueRev = 0.0F;
    }
  }

  /* End of Outputs for SubSystem: '<S2>/Subsystem' */

  /* Outport: '<Root>/RUL_Time' incorporates:
   *  Product: '<S1>/Product'
   */
  rtY.RUL_Time = rtb_Switch1 * rtDW.MovingAverage;

  /* Switch: '<S2>/Switch' incorporates:
   *  Constant: '<S2>/Constant'
   *  Inport: '<Root>/Simple_Time'
   *  Sum: '<S2>/Add'
   *  UnitDelay: '<S2>/Unit Delay'
   */
  if (rtb_RelationalOperator) {
    rtb_Switch1 = 0.0F;
  } else {
    rtb_Switch1 = rtDW.UnitDelay_DSTATE + rtU.Simple_Time;
  }

  /* End of Switch: '<S2>/Switch' */

  /* Update for Delay: '<S9>/Delay' */
  rtDW.Delay_DSTATE = rtDW.Add;

  /* Update for UnitDelay: '<S8>/Unit Delay' incorporates:
   *  DataTypeConversion: '<S8>/Data Type Conversion'
   *  Inport: '<Root>/Cycle_meas'
   */
  rtDW.UnitDelay_DSTATE_b = (uint32_T)rtU.Cycle_meas;

  /* Update for UnitDelay: '<S2>/Unit Delay2' */
  rtDW.UnitDelay2_DSTATE = rtb_Switch1;

  /* Update for UnitDelay: '<S2>/Unit Delay1' incorporates:
   *  DataTypeConversion: '<S8>/Data Type Conversion'
   *  Inport: '<Root>/Cycle_meas'
   */
  rtDW.UnitDelay1_DSTATE = (uint32_T)rtU.Cycle_meas;

  /* Update for UnitDelay: '<S2>/Unit Delay' */
  rtDW.UnitDelay_DSTATE = rtb_Switch1;
}

/* Model initialize function */
void RUL_Algo_initialize(void)
{
  {
    int32_T i;
    rtPrevZCX._Trig_ZCE = POS_ZCSIG;

    /* InitializeConditions for Delay: '<S9>/Delay' */
    rtDW.Delay_DSTATE = 6000.0F;

    /* SystemInitialize for Enabled SubSystem: '<S2>/Subsystem' */
    /* Start for MATLABSystem: '<S5>/Moving Average' */
    rtDW.obj.isInitialized = 0;
    rtDW.obj.NumChannels = -1;
    rtDW.obj.FrameLength = -1;
    rtDW.obj.matlabCodegenIsDeleted = false;
    SystemCore_setup(&rtDW.obj);

    /* InitializeConditions for MATLABSystem: '<S5>/Moving Average' */
    rtDW.obj.pCumSum = 0.0F;
    for (i = 0; i < 9; i++) {
      rtDW.obj.pCumSumRev[i] = 0.0F;
    }

    rtDW.obj.pCumRevIndex = 1.0F;
    rtDW.obj.pModValueRev = 0.0F;

    /* End of InitializeConditions for MATLABSystem: '<S5>/Moving Average' */
    /* End of SystemInitialize for SubSystem: '<S2>/Subsystem' */
  }
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
