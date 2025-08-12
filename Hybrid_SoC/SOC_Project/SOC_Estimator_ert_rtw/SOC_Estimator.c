/*
 * File: SOC_Estimator.c
 *
 * Code generated for Simulink model 'SOC_Estimator'.
 *
 * Model version                  : 1.167
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Mon Jul  7 18:52:06 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "SOC_Estimator.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include "SOC_Estimator_private.h"
#include <stdbool.h>
#include "SOC_Estimator_types.h"
#include "CalibNum.h"
#include "Calibration.h"

/* Exported block parameters */
int16_t EndCondit = 0;                 /* Variable: EndCondit
                                        * Referenced by: '<S1>/Constant4'
                                        */
int16_t StartCondit = 0;               /* Variable: StartCondit
                                        * Referenced by: '<S1>/Constant3'
                                        */

/* Block signals (default storage) */
B_SOC_Estimator_T SOC_Estimator_B;

/* Block states (default storage) */
DW_SOC_Estimator_T SOC_Estimator_DW;

/* External inputs (root inport signals with default storage) */
ExtU_SOC_Estimator_T SOC_Estimator_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_SOC_Estimator_T SOC_Estimator_Y;

/* Real-time model */
static RT_MODEL_SOC_Estimator_T SOC_Estimator_M_;
RT_MODEL_SOC_Estimator_T *const SOC_Estimator_M = &SOC_Estimator_M_;

/* Forward declaration for local functions */
static float SOC_Estimator_xnrm2(int32_t n, const float x[7], int32_t ix0);
static void SOC_Estimator_rotate(float x, float y, float *c, float *s, float *r);
static float SOC_Estimator_xnrm2_b(int32_t n, const float x[27], int32_t ix0);
static void SOC_Estimator_xgemv(int32_t m, int32_t n, const float A[27], int32_t
  ia0, const float x[27], int32_t ix0, float y[3]);
static void SOC_Estimator_xgerc(int32_t m, int32_t n, float alpha1, int32_t ix0,
  const float y[3], float A[27], int32_t ia0);
static void SOC_Estimator_qr(const float A[27], float Q[27], float R[9]);
float look1_iflf_binlxpw(float u0, const float bp0[], const float table[],
  uint32_t maxIndex)
{
  float frac;
  float yL_0d0;
  uint32_t iLeft;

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
    uint32_t bpIdx;
    uint32_t iRght;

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
  yL_0d0 = table[iLeft];
  return (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
}

float look2_iflf_pbinlcpw(float u0, float u1, const float bp0[], const float
  bp1[], const float table[], uint32_t prevIndex[], const uint32_t maxIndex[],
  uint32_t stride)
{
  float fractions[2];
  float frac;
  float yL_0d0;
  float yL_0d1;
  uint32_t bpIndices[2];
  uint32_t bpIdx;
  uint32_t found;
  uint32_t iLeft;
  uint32_t iRght;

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
     Overflow mode: 'portable wrapping'
   */
  iLeft = bpIdx * stride + bpIndices[0U];
  yL_0d0 = table[iLeft];
  yL_0d0 += (table[iLeft + 1U] - yL_0d0) * fractions[0U];
  iLeft += stride;
  yL_0d1 = table[iLeft];
  return (((table[iLeft + 1U] - yL_0d1) * fractions[0U] + yL_0d1) - yL_0d0) *
    frac + yL_0d0;
}

int32_t div_nde_s32_floor(int32_t numerator, int32_t denominator)
{
  return (((numerator < 0) != (denominator < 0)) && (numerator % denominator !=
           0) ? -1 : 0) + numerator / denominator;
}

/* Function for MATLAB Function: '<S11>/updatePy2' */
static float SOC_Estimator_xnrm2(int32_t n, const float x[7], int32_t ix0)
{
  float y;
  int32_t k;
  y = 0.0F;
  if (n >= 1) {
    if (n == 1) {
      y = fabsf(x[ix0 - 1]);
    } else {
      float scale;
      int32_t kend;
      scale = 1.29246971E-26F;
      kend = ix0 + n;
      for (k = ix0; k < kend; k++) {
        float absxk;
        absxk = fabsf(x[k - 1]);
        if (absxk > scale) {
          float t;
          t = scale / absxk;
          y = y * t * t + 1.0F;
          scale = absxk;
        } else {
          float t;
          t = absxk / scale;
          y += t * t;
        }
      }

      y = scale * sqrtf(y);
    }
  }

  return y;
}

float rt_hypotf(float u0, float u1)
{
  float a;
  float b;
  float y;
  a = fabsf(u0);
  b = fabsf(u1);
  if (a < b) {
    a /= b;
    y = sqrtf(a * a + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = sqrtf(b * b + 1.0F) * a;
  } else {
    y = a * 1.41421354F;
  }

  return y;
}

/* Function for MATLAB Function: '<S11>/updatePy2' */
static void SOC_Estimator_rotate(float x, float y, float *c, float *s, float *r)
{
  float absx;
  float absy;
  float rho;
  float xx;
  float yy;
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
    rho = rt_hypotf(absx, fabsf(yy));
    *c = absx / rho;
    xx /= absx;
    *s = xx * yy / rho;
    *r = rho * absy * xx;
  }
}

/* Function for MATLAB Function: '<S11>/updateP2' */
static float SOC_Estimator_xnrm2_b(int32_t n, const float x[27], int32_t ix0)
{
  float y;
  int32_t k;
  y = 0.0F;
  if (n >= 1) {
    if (n == 1) {
      y = fabsf(x[ix0 - 1]);
    } else {
      float scale;
      int32_t kend;
      scale = 1.29246971E-26F;
      kend = ix0 + n;
      for (k = ix0; k < kend; k++) {
        float absxk;
        absxk = fabsf(x[k - 1]);
        if (absxk > scale) {
          float t;
          t = scale / absxk;
          y = y * t * t + 1.0F;
          scale = absxk;
        } else {
          float t;
          t = absxk / scale;
          y += t * t;
        }
      }

      y = scale * sqrtf(y);
    }
  }

  return y;
}

/* Function for MATLAB Function: '<S11>/updateP2' */
static void SOC_Estimator_xgemv(int32_t m, int32_t n, const float A[27], int32_t
  ia0, const float x[27], int32_t ix0, float y[3])
{
  int32_t b_iy;
  int32_t ia;
  if ((m != 0) && (n != 0)) {
    int32_t b;
    if (n - 1 >= 0) {
      memset(&y[0], 0, (uint32_t)n * sizeof(float));
    }

    b = (n - 1) * 9 + ia0;
    for (b_iy = ia0; b_iy <= b; b_iy += 9) {
      float c;
      int32_t d;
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

/* Function for MATLAB Function: '<S11>/updateP2' */
static void SOC_Estimator_xgerc(int32_t m, int32_t n, float alpha1, int32_t ix0,
  const float y[3], float A[27], int32_t ia0)
{
  int32_t ijA;
  int32_t j;
  if (alpha1 != 0.0F) {
    int32_t jA;
    jA = ia0;
    for (j = 0; j < n; j++) {
      float temp;
      temp = y[j];
      if (temp != 0.0F) {
        int32_t b;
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

/* Function for MATLAB Function: '<S11>/updateP2' */
static void SOC_Estimator_qr(const float A[27], float Q[27], float R[9])
{
  __m128 tmp;
  float atmp;
  float b_A;
  float beta1;
  int32_t b_coltop;
  int32_t b_lastv;
  int32_t c_k;
  int32_t d_k;
  int32_t e;
  int32_t exitg1;
  int32_t knt;
  bool exitg2;
  memcpy(&SOC_Estimator_B.b_A[0], &A[0], 27U * sizeof(float));
  SOC_Estimator_B.work[0] = 0.0F;
  SOC_Estimator_B.work[1] = 0.0F;
  SOC_Estimator_B.work[2] = 0.0F;
  for (SOC_Estimator_B.d_i = 0; SOC_Estimator_B.d_i < 3; SOC_Estimator_B.d_i++)
  {
    SOC_Estimator_B.ii = SOC_Estimator_B.d_i * 9 + SOC_Estimator_B.d_i;
    atmp = SOC_Estimator_B.b_A[SOC_Estimator_B.ii];
    b_lastv = SOC_Estimator_B.ii + 2;
    SOC_Estimator_B.tau[SOC_Estimator_B.d_i] = 0.0F;
    beta1 = SOC_Estimator_xnrm2_b(8 - SOC_Estimator_B.d_i, SOC_Estimator_B.b_A,
      SOC_Estimator_B.ii + 2);
    if (beta1 != 0.0F) {
      b_A = SOC_Estimator_B.b_A[SOC_Estimator_B.ii];
      beta1 = rt_hypotf(b_A, beta1);
      if (b_A >= 0.0F) {
        beta1 = -beta1;
      }

      if (fabsf(beta1) < 9.86076132E-32F) {
        knt = 0;
        b_coltop = (SOC_Estimator_B.ii - SOC_Estimator_B.d_i) + 9;
        do {
          knt++;
          e = (((((b_coltop - SOC_Estimator_B.ii) - 1) / 4) << 2) +
               SOC_Estimator_B.ii) + 2;
          d_k = e - 4;
          for (c_k = b_lastv; c_k <= d_k; c_k += 4) {
            tmp = _mm_loadu_ps(&SOC_Estimator_B.b_A[c_k - 1]);
            _mm_storeu_ps(&SOC_Estimator_B.b_A[c_k - 1], _mm_mul_ps(tmp,
              _mm_set1_ps(1.01412048E+31F)));
          }

          for (c_k = e; c_k <= b_coltop; c_k++) {
            SOC_Estimator_B.b_A[c_k - 1] *= 1.01412048E+31F;
          }

          beta1 *= 1.01412048E+31F;
          atmp *= 1.01412048E+31F;
        } while ((fabsf(beta1) < 9.86076132E-32F) && (knt < 20));

        beta1 = rt_hypotf(atmp, SOC_Estimator_xnrm2_b(8 - SOC_Estimator_B.d_i,
          SOC_Estimator_B.b_A, SOC_Estimator_B.ii + 2));
        if (atmp >= 0.0F) {
          beta1 = -beta1;
        }

        SOC_Estimator_B.tau[SOC_Estimator_B.d_i] = (beta1 - atmp) / beta1;
        atmp = 1.0F / (atmp - beta1);
        for (c_k = b_lastv; c_k <= d_k; c_k += 4) {
          tmp = _mm_loadu_ps(&SOC_Estimator_B.b_A[c_k - 1]);
          _mm_storeu_ps(&SOC_Estimator_B.b_A[c_k - 1], _mm_mul_ps(tmp,
            _mm_set1_ps(atmp)));
        }

        for (c_k = e; c_k <= b_coltop; c_k++) {
          SOC_Estimator_B.b_A[c_k - 1] *= atmp;
        }

        for (b_lastv = 0; b_lastv < knt; b_lastv++) {
          beta1 *= 9.86076132E-32F;
        }

        atmp = beta1;
      } else {
        SOC_Estimator_B.tau[SOC_Estimator_B.d_i] = (beta1 - b_A) / beta1;
        atmp = 1.0F / (b_A - beta1);
        e = (SOC_Estimator_B.ii - SOC_Estimator_B.d_i) + 9;
        knt = (((((e - SOC_Estimator_B.ii) - 1) / 4) << 2) + SOC_Estimator_B.ii)
          + 2;
        b_coltop = knt - 4;
        for (d_k = b_lastv; d_k <= b_coltop; d_k += 4) {
          tmp = _mm_loadu_ps(&SOC_Estimator_B.b_A[d_k - 1]);
          _mm_storeu_ps(&SOC_Estimator_B.b_A[d_k - 1], _mm_mul_ps(tmp,
            _mm_set1_ps(atmp)));
        }

        for (d_k = knt; d_k <= e; d_k++) {
          SOC_Estimator_B.b_A[d_k - 1] *= atmp;
        }

        atmp = beta1;
      }
    }

    SOC_Estimator_B.b_A[SOC_Estimator_B.ii] = atmp;
    if (SOC_Estimator_B.d_i + 1 < 3) {
      SOC_Estimator_B.b_A[SOC_Estimator_B.ii] = 1.0F;
      if (SOC_Estimator_B.tau[SOC_Estimator_B.d_i] != 0.0F) {
        b_lastv = 9 - SOC_Estimator_B.d_i;
        knt = (SOC_Estimator_B.ii - SOC_Estimator_B.d_i) + 8;
        while ((b_lastv > 0) && (SOC_Estimator_B.b_A[knt] == 0.0F)) {
          b_lastv--;
          knt--;
        }

        knt = 2 - SOC_Estimator_B.d_i;
        exitg2 = false;
        while ((!exitg2) && (knt > 0)) {
          b_coltop = ((knt - 1) * 9 + SOC_Estimator_B.ii) + 9;
          e = b_coltop;
          do {
            exitg1 = 0;
            if (e + 1 <= b_coltop + b_lastv) {
              if (SOC_Estimator_B.b_A[e] != 0.0F) {
                exitg1 = 1;
              } else {
                e++;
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
        SOC_Estimator_xgemv(b_lastv, knt, SOC_Estimator_B.b_A,
                            SOC_Estimator_B.ii + 10, SOC_Estimator_B.b_A,
                            SOC_Estimator_B.ii + 1, SOC_Estimator_B.work);
        SOC_Estimator_xgerc(b_lastv, knt,
                            -SOC_Estimator_B.tau[SOC_Estimator_B.d_i],
                            SOC_Estimator_B.ii + 1, SOC_Estimator_B.work,
                            SOC_Estimator_B.b_A, SOC_Estimator_B.ii + 10);
      }

      SOC_Estimator_B.b_A[SOC_Estimator_B.ii] = atmp;
    }
  }

  for (SOC_Estimator_B.d_i = 0; SOC_Estimator_B.d_i < 3; SOC_Estimator_B.d_i++)
  {
    for (SOC_Estimator_B.ii = 0; SOC_Estimator_B.ii <= SOC_Estimator_B.d_i;
         SOC_Estimator_B.ii++) {
      R[SOC_Estimator_B.ii + 3 * SOC_Estimator_B.d_i] = SOC_Estimator_B.b_A[9 *
        SOC_Estimator_B.d_i + SOC_Estimator_B.ii];
    }

    for (SOC_Estimator_B.ii = SOC_Estimator_B.d_i + 2; SOC_Estimator_B.ii < 4;
         SOC_Estimator_B.ii++) {
      R[(SOC_Estimator_B.ii + 3 * SOC_Estimator_B.d_i) - 1] = 0.0F;
    }

    SOC_Estimator_B.work[SOC_Estimator_B.d_i] = 0.0F;
  }

  for (SOC_Estimator_B.d_i = 2; SOC_Estimator_B.d_i >= 0; SOC_Estimator_B.d_i--)
  {
    SOC_Estimator_B.ii = (SOC_Estimator_B.d_i * 9 + SOC_Estimator_B.d_i) + 10;
    if (SOC_Estimator_B.d_i + 1 < 3) {
      SOC_Estimator_B.b_A[SOC_Estimator_B.ii - 10] = 1.0F;
      if (SOC_Estimator_B.tau[SOC_Estimator_B.d_i] != 0.0F) {
        b_lastv = 9 - SOC_Estimator_B.d_i;
        knt = SOC_Estimator_B.ii - SOC_Estimator_B.d_i;
        while ((b_lastv > 0) && (SOC_Estimator_B.b_A[knt - 2] == 0.0F)) {
          b_lastv--;
          knt--;
        }

        knt = 2 - SOC_Estimator_B.d_i;
        exitg2 = false;
        while ((!exitg2) && (knt > 0)) {
          b_coltop = (knt - 1) * 9 + SOC_Estimator_B.ii;
          e = b_coltop;
          do {
            exitg1 = 0;
            if (e <= (b_coltop + b_lastv) - 1) {
              if (SOC_Estimator_B.b_A[e - 1] != 0.0F) {
                exitg1 = 1;
              } else {
                e++;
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
        SOC_Estimator_xgemv(b_lastv, knt, SOC_Estimator_B.b_A,
                            SOC_Estimator_B.ii, SOC_Estimator_B.b_A,
                            SOC_Estimator_B.ii - 9, SOC_Estimator_B.work);
        SOC_Estimator_xgerc(b_lastv, knt,
                            -SOC_Estimator_B.tau[SOC_Estimator_B.d_i],
                            SOC_Estimator_B.ii - 9, SOC_Estimator_B.work,
                            SOC_Estimator_B.b_A, SOC_Estimator_B.ii);
      }
    }

    b_lastv = SOC_Estimator_B.ii - SOC_Estimator_B.d_i;
    knt = (((((b_lastv - SOC_Estimator_B.ii) + 8) / 4) << 2) +
           SOC_Estimator_B.ii) - 8;
    b_coltop = knt - 4;
    for (e = SOC_Estimator_B.ii - 8; e <= b_coltop; e += 4) {
      tmp = _mm_loadu_ps(&SOC_Estimator_B.b_A[e - 1]);
      _mm_storeu_ps(&SOC_Estimator_B.b_A[e - 1], _mm_mul_ps(tmp, _mm_set1_ps
        (-SOC_Estimator_B.tau[SOC_Estimator_B.d_i])));
    }

    for (e = knt; e < b_lastv; e++) {
      SOC_Estimator_B.b_A[e - 1] *= -SOC_Estimator_B.tau[SOC_Estimator_B.d_i];
    }

    SOC_Estimator_B.b_A[SOC_Estimator_B.ii - 10] = 1.0F -
      SOC_Estimator_B.tau[SOC_Estimator_B.d_i];
    for (b_lastv = 0; b_lastv < SOC_Estimator_B.d_i; b_lastv++) {
      SOC_Estimator_B.b_A[(SOC_Estimator_B.ii - b_lastv) - 11] = 0.0F;
    }
  }

  for (SOC_Estimator_B.d_i = 0; SOC_Estimator_B.d_i < 9; SOC_Estimator_B.d_i++)
  {
    Q[SOC_Estimator_B.d_i] = SOC_Estimator_B.b_A[SOC_Estimator_B.d_i];
    Q[SOC_Estimator_B.d_i + 9] = SOC_Estimator_B.b_A[SOC_Estimator_B.d_i + 9];
    Q[SOC_Estimator_B.d_i + 18] = SOC_Estimator_B.b_A[SOC_Estimator_B.d_i + 18];
  }
}

/* Model step function */
void SOC_Estimator_step(void)
{
  __m128 tmp;
  float *rtb_Reshape_i_0;
  bool errorCondition;

  /* Switch: '<S6>/Switch' incorporates:
   *  Constant: '<S6>/Constant2'
   *  Inport: '<Root>/SoCColomb'
   *  UnitDelay: '<S6>/Unit Delay1'
   */
  if (SOC_Estimator_DW.UnitDelay1_DSTATE_a) {
    SOC_Estimator_B.Switch = SOC_Estimator_U.SoCColomb;
  } else {
    SOC_Estimator_B.Switch = 0.0F;
  }

  /* End of Switch: '<S6>/Switch' */

  /* Outputs for Iterator SubSystem: '<S1>/Subsystem' incorporates:
   *  ForEach: '<S3>/For Each'
   */
  for (SOC_Estimator_B.ForEach_itr = 0; SOC_Estimator_B.ForEach_itr <
       NumberOfCells; SOC_Estimator_B.ForEach_itr++) {
    /* ForEachSliceSelector generated from: '<S3>/CellTemperature' incorporates:
     *  UnitDelay: '<S1>/Unit Delay3'
     */
    SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
      SOC_Estimator_DW.UnitDelay3_DSTATE[SOC_Estimator_B.ForEach_itr];

    /* Delay: '<S10>/Delay' incorporates:
     *  Constant: '<S10>/Constant1'
     *  ForEachSliceSelector generated from: '<S3>/InitialR0'
     *  ForEachSliceSelector generated from: '<S3>/InitialSOC'
     *  Inport: '<Root>/R00'
     *  Inport: '<Root>/SOC0'
     *  Reshape: '<S10>/Reshape'
     */
    if (SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].icLoad) {
      SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[0] =
        SOC_Estimator_U.SOC0[SOC_Estimator_B.ForEach_itr];
      SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[1] =
        0.0F;
      SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[2] =
        SOC_Estimator_U.R00[SOC_Estimator_B.ForEach_itr];
    }

    /* Product: '<S12>/Matrix Multiply' incorporates:
     *  Constant: '<S12>/Constant1'
     *  Delay: '<S10>/Delay'
     *  Math: '<S11>/Math Function'
     */
    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 3; SOC_Estimator_B.d_k++)
    {
      SOC_Estimator_B.MathFunction[3 * SOC_Estimator_B.d_k] =
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[0];
      SOC_Estimator_B.MathFunction[3 * SOC_Estimator_B.d_k + 1] =
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[1];
      SOC_Estimator_B.MathFunction[3 * SOC_Estimator_B.d_k + 2] =
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[2];
    }

    /* End of Product: '<S12>/Matrix Multiply' */

    /* Gain: '<S12>/Gain' incorporates:
     *  UnitDelay: '<S8>/Unit Delay - P1'
     */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 9; SOC_Estimator_B.i++) {
      SOC_Estimator_B.Gain_l[SOC_Estimator_B.i] = 1.73205078F *
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        UnitDelayP1_DSTATE[SOC_Estimator_B.i];
    }

    /* End of Gain: '<S12>/Gain' */

    /* Assignment: '<S12>/Assignment2' incorporates:
     *  Assignment: '<S12>/Assignment'
     */
    memset(&SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].Assignment2
           [0], 0, 21U * sizeof(float));
    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 3; SOC_Estimator_B.d_k++)
    {
      /* Assignment: '<S12>/Assignment' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  Delay: '<S10>/Delay'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.d_k] =
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Delay_DSTATE[SOC_Estimator_B.d_k];

      /* Sum: '<S12>/Sum' incorporates:
       *  Gain: '<S12>/Gain'
       *  Math: '<S11>/Math Function'
       */
      SOC_Estimator_B.Switch_j = SOC_Estimator_B.MathFunction[3 *
        SOC_Estimator_B.d_k];
      SOC_Estimator_B.uDLookupTable = SOC_Estimator_B.Gain_l[3 *
        SOC_Estimator_B.d_k];

      /* Assignment: '<S12>/Assignment1' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  Sum: '<S12>/Sum'
       */
      SOC_Estimator_B.i = (SOC_Estimator_B.d_k + 1) * 3;
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.i] = SOC_Estimator_B.Switch_j +
        SOC_Estimator_B.uDLookupTable;

      /* Assignment: '<S12>/Assignment2' incorporates:
       *  Sum: '<S12>/Sum1'
       */
      SOC_Estimator_B.iAcol = (SOC_Estimator_B.d_k + 4) * 3;
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.iAcol] = SOC_Estimator_B.Switch_j -
        SOC_Estimator_B.uDLookupTable;

      /* Sum: '<S12>/Sum' incorporates:
       *  Gain: '<S12>/Gain'
       *  Math: '<S11>/Math Function'
       */
      SOC_Estimator_B.rtb_MathFunction_tmp = 3 * SOC_Estimator_B.d_k + 1;
      SOC_Estimator_B.Switch_j =
        SOC_Estimator_B.MathFunction[SOC_Estimator_B.rtb_MathFunction_tmp];
      SOC_Estimator_B.uDLookupTable =
        SOC_Estimator_B.Gain_l[SOC_Estimator_B.rtb_MathFunction_tmp];

      /* Assignment: '<S12>/Assignment1' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  Sum: '<S12>/Sum'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.i + 1] = SOC_Estimator_B.Switch_j +
        SOC_Estimator_B.uDLookupTable;

      /* Assignment: '<S12>/Assignment2' incorporates:
       *  Sum: '<S12>/Sum1'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.iAcol + 1] = SOC_Estimator_B.Switch_j -
        SOC_Estimator_B.uDLookupTable;

      /* Sum: '<S12>/Sum' incorporates:
       *  Gain: '<S12>/Gain'
       *  Math: '<S11>/Math Function'
       */
      SOC_Estimator_B.rtb_MathFunction_tmp = 3 * SOC_Estimator_B.d_k + 2;
      SOC_Estimator_B.Switch_j =
        SOC_Estimator_B.MathFunction[SOC_Estimator_B.rtb_MathFunction_tmp];
      SOC_Estimator_B.uDLookupTable =
        SOC_Estimator_B.Gain_l[SOC_Estimator_B.rtb_MathFunction_tmp];

      /* Assignment: '<S12>/Assignment1' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  Sum: '<S12>/Sum'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.i + 2] = SOC_Estimator_B.Switch_j +
        SOC_Estimator_B.uDLookupTable;

      /* Assignment: '<S12>/Assignment2' incorporates:
       *  Sum: '<S12>/Sum1'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.iAcol + 2] = SOC_Estimator_B.Switch_j -
        SOC_Estimator_B.uDLookupTable;
    }

    /* Outputs for Iterator SubSystem: '<S11>/State function' incorporates:
     *  ForEach: '<S18>/For Each'
     */
    for (SOC_Estimator_B.ForEach_itr_o = 0; SOC_Estimator_B.ForEach_itr_o < 7;
         SOC_Estimator_B.ForEach_itr_o++) {
      /* Switch: '<S26>/Switch' incorporates:
       *  Gain: '<S13>/Gain'
       *  Gain: '<S26>/Gain'
       *  Gain: '<S8>/Gain'
       *  Inport: '<Root>/CFG_Use_SocColomb'
       *  Inport: '<Root>/Duration'
       *  Product: '<S26>/Divide3'
       *  UnitDelay: '<S1>/Unit Delay6'
       *  UnitDelay: '<S5>/Unit Delay1'
       */
      if (SOC_Estimator_U.CFG_Use_SocColomb) {
        SOC_Estimator_B.uDLookupTable = -SOC_Estimator_B.Switch;
      } else {
        SOC_Estimator_B.uDLookupTable = -0.000277777785F *
          -SOC_Estimator_DW.UnitDelay1_DSTATE * SOC_Estimator_U.Duration /
          SOC_Estimator_DW.UnitDelay6_DSTATE_j;
      }

      /* End of Switch: '<S26>/Switch' */

      /* ForEachSliceSelector generated from: '<S18>/X' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  Lookup_n-D: '<S26>/C1'
       *  Lookup_n-D: '<S26>/R1'
       */
      SOC_Estimator_B.t = SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[3 * SOC_Estimator_B.ForEach_itr_o];

      /* Lookup_n-D: '<S26>/R1' incorporates:
       *  ForEachSliceSelector generated from: '<S18>/X'
       *  ForEachSliceSelector generated from: '<S3>/CellTemperature'
       */
      SOC_Estimator_B.Switch_j = look2_iflf_pbinlcpw(SOC_Estimator_B.t,
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp,
        SOC_Estimator_ConstP.pooled5, SOC_Estimator_ConstP.pooled6,
        SOC_Estimator_ConstP.R1_tableData,
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .CoreSubsys[SOC_Estimator_B.ForEach_itr_o].m_bpIndex,
        SOC_Estimator_ConstP.pooled10, 11U);

      /* Lookup_n-D: '<S26>/C1' incorporates:
       *  Constant: '<S26>/Constant'
       *  ForEachSliceSelector generated from: '<S3>/CellTemperature'
       */
      SOC_Estimator_B.Add_l = look2_iflf_pbinlcpw(SOC_Estimator_B.t,
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp,
        SOC_Estimator_ConstP.pooled5, SOC_Estimator_ConstP.pooled6,
        SOC_Estimator_ConstP.Constant_Value,
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .CoreSubsys[SOC_Estimator_B.ForEach_itr_o].m_bpIndex_e,
        SOC_Estimator_ConstP.pooled10, 11U);

      /* Selector: '<S18>/Selector' incorporates:
       *  Constant: '<S18>/Constant'
       */
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k =
        SOC_Estimator_ConstP.pooled3[SOC_Estimator_B.ForEach_itr_o];

      /* Sum: '<S26>/Add' incorporates:
       *  Product: '<S26>/Product'
       */
      SOC_Estimator_B.uDLookupTable = SOC_Estimator_B.uDLookupTable *
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .CoreSubsys[SOC_Estimator_B.ForEach_itr_o].Probe[0] + SOC_Estimator_B.t;

      /* ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i' incorporates:
       *  Product: '<S18>/Product'
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[3 *
        SOC_Estimator_B.ForEach_itr_o] =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k *
        SOC_Estimator_B.uDLookupTable;

      /* ForEachSliceAssignment generated from: '<S18>/xk1' incorporates:
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[3 * SOC_Estimator_B.ForEach_itr_o] =
        SOC_Estimator_B.uDLookupTable;

      /* Sum: '<S26>/Add' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i'
       *  ForEachSliceAssignment generated from: '<S18>/xk1'
       *  ForEachSliceSelector generated from: '<S18>/X'
       *  Gain: '<S8>/Gain'
       *  Product: '<S26>/Divide1'
       *  Product: '<S26>/Divide2'
       *  Product: '<S26>/Product'
       *  Product: '<S26>/Product1'
       *  Sum: '<S26>/Add1'
       *  UnitDelay: '<S5>/Unit Delay1'
       */
      SOC_Estimator_B.i = 3 * SOC_Estimator_B.ForEach_itr_o + 1;
      SOC_Estimator_B.uDLookupTable =
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.i];
      SOC_Estimator_B.uDLookupTable += (-SOC_Estimator_DW.UnitDelay1_DSTATE /
        SOC_Estimator_B.Add_l - SOC_Estimator_B.uDLookupTable /
        (SOC_Estimator_B.Switch_j * SOC_Estimator_B.Add_l)) *
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .CoreSubsys[SOC_Estimator_B.ForEach_itr_o].Probe[0];

      /* ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i' incorporates:
       *  Product: '<S18>/Product'
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[SOC_Estimator_B.i] =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k *
        SOC_Estimator_B.uDLookupTable;

      /* ForEachSliceAssignment generated from: '<S18>/xk1' incorporates:
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[SOC_Estimator_B.i] =
        SOC_Estimator_B.uDLookupTable;

      /* ForEachSliceSelector generated from: '<S18>/X' incorporates:
       *  ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i'
       *  ForEachSliceAssignment generated from: '<S18>/xk1'
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.i = 3 * SOC_Estimator_B.ForEach_itr_o + 2;

      /* Sum: '<S26>/Add' incorporates:
       *  Assignment: '<S12>/Assignment2'
       *  ForEachSliceSelector generated from: '<S18>/X'
       */
      SOC_Estimator_B.uDLookupTable =
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr]
        .Assignment2[SOC_Estimator_B.i];

      /* ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i' incorporates:
       *  Product: '<S18>/Product'
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[SOC_Estimator_B.i] =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k *
        SOC_Estimator_B.uDLookupTable;

      /* ForEachSliceAssignment generated from: '<S18>/xk1' incorporates:
       *  Sum: '<S26>/Add'
       */
      SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[SOC_Estimator_B.i] =
        SOC_Estimator_B.uDLookupTable;
    }

    /* End of Outputs for SubSystem: '<S11>/State function' */

    /* Sum: '<S11>/Sum of Elements' incorporates:
     *  ForEachSliceAssignment generated from: '<S18>/Wm_i*xk1_i'
     */
    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 3; SOC_Estimator_B.d_k++)
    {
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = -0.0F;
      for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
           SOC_Estimator_B.iAcol++) {
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k +=
          SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[SOC_Estimator_B.iAcol * 3
          + SOC_Estimator_B.d_k];
      }

      SOC_Estimator_B.SumofElements[SOC_Estimator_B.d_k] =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
    }

    /* End of Sum: '<S11>/Sum of Elements' */

    /* Outputs for Iterator SubSystem: '<S11>/Measurement function' incorporates:
     *  ForEach: '<S17>/For Each'
     */
    for (SOC_Estimator_B.ForEach_itr_f = 0; SOC_Estimator_B.ForEach_itr_f < 7;
         SOC_Estimator_B.ForEach_itr_f++) {
      /* Lookup_n-D: '<S24>/OCV Table' incorporates:
       *  ForEachSliceAssignment generated from: '<S18>/xk1'
       *  ForEachSliceSelector generated from: '<S17>/X'
       *  ForEachSliceSelector generated from: '<S3>/CellTemperature'
       */
      SOC_Estimator_B.uDLookupTable = look2_iflf_pbinlcpw
        (SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
         ImpAsg_InsertedFor_xk1_at_inpor[3 * SOC_Estimator_B.ForEach_itr_f],
         SOC_Estimator_B.ImpSel_InsertedFor_CellTemp,
         SOC_Estimator_ConstP.pooled5, SOC_Estimator_ConstP.pooled6,
         SOC_Estimator_ConstP.OCVTable_tableData,
         SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr]
         .CoreSubsys_p[SOC_Estimator_B.ForEach_itr_f].m_bpIndex,
         SOC_Estimator_ConstP.pooled10, 11U);

      /* Sum: '<S24>/Add2' incorporates:
       *  ForEachSliceAssignment generated from: '<S18>/xk1'
       *  ForEachSliceSelector generated from: '<S17>/X'
       *  Gain: '<S8>/Gain'
       *  Product: '<S24>/Product2'
       *  UnitDelay: '<S5>/Unit Delay1'
       */
      SOC_Estimator_B.Switch_j = (SOC_Estimator_B.uDLookupTable -
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[3 * SOC_Estimator_B.ForEach_itr_f + 2] *
        -SOC_Estimator_DW.UnitDelay1_DSTATE) -
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[3 * SOC_Estimator_B.ForEach_itr_f + 1];

      /* ForEachSliceAssignment generated from: '<S17>/Wm_i*y_i' incorporates:
       *  Constant: '<S17>/Constant'
       *  Product: '<S17>/Product'
       *  Selector: '<S17>/Selector'
       */
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.ForEach_itr_f]
        = SOC_Estimator_ConstP.pooled3[SOC_Estimator_B.ForEach_itr_f] *
        SOC_Estimator_B.Switch_j;

      /* ForEachSliceAssignment generated from: '<S17>/y' */
      SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.ForEach_itr_f]
        = SOC_Estimator_B.Switch_j;
    }

    /* End of Outputs for SubSystem: '<S11>/Measurement function' */

    /* Sum: '<S11>/Sum of Elements1' incorporates:
     *  ForEachSliceAssignment generated from: '<S17>/Wm_i*y_i'
     */
    SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = -0.0F;
    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 7; SOC_Estimator_B.d_k++)
    {
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k +=
        SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.d_k];
    }

    /* Sum: '<S8>/Sum' incorporates:
     *  ForEachSliceSelector generated from: '<S3>/CellVoltage'
     *  Sum: '<S11>/Sum of Elements1'
     *  UnitDelay: '<S1>/Unit Delay2'
     */
    SOC_Estimator_B.Switch_j =
      SOC_Estimator_DW.UnitDelay2_DSTATE[SOC_Estimator_B.ForEach_itr] -
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;

    /* MATLAB Function: '<S11>/updatePy2' incorporates:
     *  Constant: '<S19>/Constant'
     *  ForEachSliceAssignment generated from: '<S17>/y'
     *  Sum: '<S11>/Sum of Elements1'
     */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i <= 0; SOC_Estimator_B.i += 4)
    {
      tmp = _mm_loadu_ps
        (&SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.i]);
      _mm_storeu_ps(&SOC_Estimator_B.Y1[SOC_Estimator_B.i], _mm_sub_ps(tmp,
        _mm_set1_ps(SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k)));
      SOC_Estimator_B.fv[0] = fabsf
        (SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i]);
      SOC_Estimator_B.fv[1] = fabsf
        (SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i + 1]);
      SOC_Estimator_B.fv[2] = fabsf
        (SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i + 2]);
      SOC_Estimator_B.fv[3] = fabsf
        (SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i + 3]);
      tmp = _mm_loadu_ps(&SOC_Estimator_B.fv[0]);
      _mm_storeu_ps
        (&SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.i],
         _mm_sqrt_ps(tmp));
    }

    for (SOC_Estimator_B.i = 4; SOC_Estimator_B.i < 7; SOC_Estimator_B.i++) {
      SOC_Estimator_B.Y1[SOC_Estimator_B.i] =
        SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.i] -
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.i] = sqrtf
        (fabsf(SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i]));
    }

    memset(&SOC_Estimator_B.b[0], 0, 49U * sizeof(float));
    for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
         SOC_Estimator_B.iAcol++) {
      SOC_Estimator_B.b[SOC_Estimator_B.iAcol + 7 * SOC_Estimator_B.iAcol] =
        SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.iAcol];
    }

    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 7; SOC_Estimator_B.d_k++)
    {
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = 0.0F;
      for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
           SOC_Estimator_B.iAcol++) {
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k += SOC_Estimator_B.b[7 *
          SOC_Estimator_B.d_k + SOC_Estimator_B.iAcol] *
          SOC_Estimator_B.Y1[SOC_Estimator_B.iAcol];
      }

      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.d_k] =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
    }

    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 6; SOC_Estimator_B.d_k++)
    {
      SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.d_k] =
        SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.d_k + 1];
    }

    SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[6] =
      SOC_Estimator_ConstB.CoreSubsys.Switch1;
    SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k =
      SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[0];
    SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = SOC_Estimator_xnrm2(6,
      SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp, 2);
    if (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp != 0.0F) {
      SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = rt_hypotf
        (SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[0],
         SOC_Estimator_B.ImpSel_InsertedFor_CellTemp);
      if (SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[0] >= 0.0F) {
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
          -SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
      }

      if (fabsf(SOC_Estimator_B.ImpSel_InsertedFor_CellTemp) < 9.86076132E-32F)
      {
        SOC_Estimator_B.i = 0;
        do {
          SOC_Estimator_B.i++;
          for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k <= 0;
               SOC_Estimator_B.d_k += 4) {
            tmp = _mm_loadu_ps
              (&SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.d_k
               + 1]);
            _mm_storeu_ps
              (&SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.d_k
               + 1], _mm_mul_ps(tmp, _mm_set1_ps(1.01412048E+31F)));
          }

          for (SOC_Estimator_B.d_k = 4; SOC_Estimator_B.d_k < 6;
               SOC_Estimator_B.d_k++) {
            SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp[SOC_Estimator_B.d_k + 1]
              *= 1.01412048E+31F;
          }

          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp *= 1.01412048E+31F;
          SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k *= 1.01412048E+31F;
        } while ((fabsf(SOC_Estimator_B.ImpSel_InsertedFor_CellTemp) <
                  9.86076132E-32F) && (SOC_Estimator_B.i < 20));

        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = rt_hypotf
          (SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k, SOC_Estimator_xnrm2
           (6, SOC_Estimator_B.ImpAsg_InsertedFor_y_at_inp, 2));
        if (SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k >= 0.0F) {
          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
            -SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
        }

        for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < SOC_Estimator_B.i;
             SOC_Estimator_B.d_k++) {
          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp *= 9.86076132E-32F;
        }

        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k =
          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
      } else {
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k =
          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
      }
    }

    SOC_Estimator_rotate(SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k,
                         SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[0],
                         &SOC_Estimator_B.Add_l, &SOC_Estimator_B.uDLookupTable,
                         &SOC_Estimator_B.ImpSel_InsertedFor_CellTemp);

    /* MATLAB Function: '<S11>/updateP2' incorporates:
     *  Constant: '<S20>/Constant'
     *  ForEachSliceAssignment generated from: '<S18>/xk1'
     *  MATLAB Function: '<S11>/updatePy2'
     *  Sum: '<S11>/Sum of Elements'
     *  Switch: '<S20>/Switch1'
     */
    SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k =
      SOC_Estimator_B.SumofElements[0];
    SOC_Estimator_B.Add_l = SOC_Estimator_B.SumofElements[1];
    SOC_Estimator_B.uDLookupTable = SOC_Estimator_B.SumofElements[2];
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 7; SOC_Estimator_B.i++) {
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[3 * SOC_Estimator_B.i] =
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[3 * SOC_Estimator_B.i] -
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
      SOC_Estimator_B.d_k = 3 * SOC_Estimator_B.i + 1;
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[SOC_Estimator_B.d_k] =
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[SOC_Estimator_B.d_k] -
        SOC_Estimator_B.Add_l;
      SOC_Estimator_B.d_k = 3 * SOC_Estimator_B.i + 2;
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[SOC_Estimator_B.d_k] =
        SOC_Estimator_B.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        ImpAsg_InsertedFor_xk1_at_inpor[SOC_Estimator_B.d_k] -
        SOC_Estimator_B.uDLookupTable;
      SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.i] = sqrtf
        (fabsf(SOC_Estimator_ConstP.pooled8[SOC_Estimator_B.i]));
    }

    memset(&SOC_Estimator_B.b[0], 0, 49U * sizeof(float));
    for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
         SOC_Estimator_B.iAcol++) {
      SOC_Estimator_B.b[SOC_Estimator_B.iAcol + 7 * SOC_Estimator_B.iAcol] =
        SOC_Estimator_B.ImpAsg_InsertedFor_Wm_iy_i_[SOC_Estimator_B.iAcol];
    }

    for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 3; SOC_Estimator_B.d_k++)
    {
      for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
           SOC_Estimator_B.iAcol++) {
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = 0.0F;
        for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 7; SOC_Estimator_B.i++)
        {
          SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k +=
            SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[3 * SOC_Estimator_B.i +
            SOC_Estimator_B.d_k] * SOC_Estimator_B.b[7 * SOC_Estimator_B.iAcol +
            SOC_Estimator_B.i];
        }

        SOC_Estimator_B.residual_m[SOC_Estimator_B.d_k + 3 *
          SOC_Estimator_B.iAcol] =
          SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
      }

      for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 6;
           SOC_Estimator_B.iAcol++) {
        SOC_Estimator_B.residual[SOC_Estimator_B.iAcol + 9 * SOC_Estimator_B.d_k]
          = SOC_Estimator_B.residual_m[(SOC_Estimator_B.iAcol + 1) * 3 +
          SOC_Estimator_B.d_k];
      }

      SOC_Estimator_B.residual[9 * SOC_Estimator_B.d_k + 6] =
        SOC_Estimator_ConstB.CoreSubsys.Switch1_f[SOC_Estimator_B.d_k];
      SOC_Estimator_B.residual[9 * SOC_Estimator_B.d_k + 7] =
        SOC_Estimator_ConstB.CoreSubsys.Switch1_f[SOC_Estimator_B.d_k + 3];
      SOC_Estimator_B.residual[9 * SOC_Estimator_B.d_k + 8] =
        SOC_Estimator_ConstB.CoreSubsys.Switch1_f[SOC_Estimator_B.d_k + 6];
    }

    SOC_Estimator_qr(SOC_Estimator_B.residual, SOC_Estimator_B.a__1,
                     SOC_Estimator_B.Gain_l);
    for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 3;
         SOC_Estimator_B.iAcol++) {
      SOC_Estimator_B.d_k = 2 - SOC_Estimator_B.iAcol;
      if (SOC_Estimator_B.d_k - 1 >= 0) {
        memset(&SOC_Estimator_B.Gain_l[(SOC_Estimator_B.iAcol << 2) + 1], 0,
               (uint32_t)SOC_Estimator_B.d_k * sizeof(float));
      }

      SOC_Estimator_B.b_c[SOC_Estimator_B.iAcol] = 0.0F;
      SOC_Estimator_B.s[SOC_Estimator_B.iAcol] = 0.0F;
    }

    SOC_Estimator_rotate(SOC_Estimator_B.Gain_l[0], SOC_Estimator_B.residual_m[0],
                         &SOC_Estimator_B.b_c[0], &SOC_Estimator_B.s[0],
                         &SOC_Estimator_B.Gain_l[0]);
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 2; SOC_Estimator_B.i++) {
      SOC_Estimator_B.t = SOC_Estimator_B.residual_m[SOC_Estimator_B.i + 1];
      for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k <= SOC_Estimator_B.i;
           SOC_Estimator_B.d_k++) {
        SOC_Estimator_B.absxk = SOC_Estimator_B.s[SOC_Estimator_B.d_k];
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = SOC_Estimator_B.absxk *
          SOC_Estimator_B.t;
        SOC_Estimator_B.b_c_c = SOC_Estimator_B.b_c[SOC_Estimator_B.d_k];
        SOC_Estimator_B.iAcol = (SOC_Estimator_B.i + 1) * 3 +
          SOC_Estimator_B.d_k;
        SOC_Estimator_B.uDLookupTable =
          SOC_Estimator_B.Gain_l[SOC_Estimator_B.iAcol];
        SOC_Estimator_B.t = SOC_Estimator_B.b_c_c * SOC_Estimator_B.t -
          SOC_Estimator_B.absxk * SOC_Estimator_B.uDLookupTable;
        SOC_Estimator_B.Gain_l[SOC_Estimator_B.iAcol] = SOC_Estimator_B.b_c_c *
          SOC_Estimator_B.uDLookupTable +
          SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;
      }

      SOC_Estimator_B.d_k = ((SOC_Estimator_B.i + 1) * 3 + SOC_Estimator_B.i) +
        1;
      SOC_Estimator_rotate(SOC_Estimator_B.Gain_l[SOC_Estimator_B.d_k],
                           SOC_Estimator_B.t,
                           &SOC_Estimator_B.b_c[SOC_Estimator_B.i + 1],
                           &SOC_Estimator_B.s[SOC_Estimator_B.i + 1],
                           &SOC_Estimator_B.Gain_l[SOC_Estimator_B.d_k]);
    }

    /* End of MATLAB Function: '<S11>/updateP2' */

    /* Math: '<S11>/Math Function' */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 7; SOC_Estimator_B.i++) {
      SOC_Estimator_B.MathFunction[SOC_Estimator_B.i] =
        SOC_Estimator_B.Y1[SOC_Estimator_B.i];
    }

    /* End of Math: '<S11>/Math Function' */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 3; SOC_Estimator_B.i++) {
      /* Product: '<S9>/Product1' */
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = 0.0F;
      for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 7; SOC_Estimator_B.d_k
           ++) {
        /* Product: '<S11>/Product5' incorporates:
         *  Constant: '<S11>/Constant'
         */
        SOC_Estimator_B.Add_l = 0.0F;
        for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 7;
             SOC_Estimator_B.iAcol++) {
          SOC_Estimator_B.Add_l += SOC_Estimator_B.ImpAsg_InsertedFor_Wm_ixk1_[3
            * SOC_Estimator_B.iAcol + SOC_Estimator_B.i] *
            SOC_Estimator_ConstP.Constant_Value_k[7 * SOC_Estimator_B.d_k +
            SOC_Estimator_B.iAcol];
        }

        /* Product: '<S9>/Product1' incorporates:
         *  Product: '<S11>/Product1'
         *  Product: '<S11>/Product5'
         */
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k += SOC_Estimator_B.Add_l
          * SOC_Estimator_B.MathFunction[SOC_Estimator_B.d_k];
      }

      /* Product: '<S9>/Product1' incorporates:
       *  MATLAB Function: '<S11>/updatePy2'
       *  Product: '<S11>/Product1'
       *  Product: '<S9>/Product6'
       */
      SOC_Estimator_B.uDLookupTable =
        SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k /
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp /
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
      SOC_Estimator_B.Kk1_h[SOC_Estimator_B.i] = SOC_Estimator_B.uDLookupTable;

      /* Sum: '<S9>/Sum' incorporates:
       *  Product: '<S9>/Product1'
       *  Product: '<S9>/Product3'
       *  Sum: '<S11>/Sum of Elements'
       */
      SOC_Estimator_B.b_c[SOC_Estimator_B.i] = SOC_Estimator_B.uDLookupTable *
        SOC_Estimator_B.Switch_j +
        SOC_Estimator_B.SumofElements[SOC_Estimator_B.i];
    }

    /* Saturate: '<S9>/Saturation' */
    if (SOC_Estimator_B.b_c[0] > SwitchOnSoc) {
      /* SignalConversion generated from: '<S10>/Delay' */
      SOC_Estimator_B.Switch_j = SwitchOnSoc;
    } else if (SOC_Estimator_B.b_c[0] < SwitchOffSoc) {
      /* SignalConversion generated from: '<S10>/Delay' */
      SOC_Estimator_B.Switch_j = SwitchOffSoc;
    } else {
      /* SignalConversion generated from: '<S10>/Delay' */
      SOC_Estimator_B.Switch_j = SOC_Estimator_B.b_c[0];
    }

    /* End of Saturate: '<S9>/Saturation' */

    /* Update for Delay: '<S10>/Delay' incorporates:
     *  SignalConversion generated from: '<S10>/Delay'
     */
    SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[1] =
      SOC_Estimator_B.b_c[1];

    /* SignalConversion generated from: '<S10>/Delay' */
    SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k = SOC_Estimator_B.b_c[2];

    /* Switch: '<S3>/Switch1' incorporates:
     *  Constant: '<S3>/Constant1'
     *  RelationalOperator: '<S3>/Relational Operator4'
     *  Reshape: '<S8>/Reshape'
     *  SignalConversion generated from: '<S10>/Delay'
     *  UnitDelay: '<S3>/Unit Delay'
     *  UnitDelay: '<S5>/Unit Delay1'
     */
    if (CurrentInvalide == SOC_Estimator_DW.UnitDelay1_DSTATE) {
      SOC_Estimator_B.Add_l =
        SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        UnitDelay_DSTATE;
    } else {
      SOC_Estimator_B.Add_l = SOC_Estimator_B.Switch_j;
    }

    /* End of Switch: '<S3>/Switch1' */

    /* Product: '<S9>/Product5' incorporates:
     *  MATLAB Function: '<S11>/updatePy2'
     *  Product: '<S9>/Product1'
     */
    SOC_Estimator_B.Kk1_h[0] *= SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
    SOC_Estimator_B.Kk1_h[1] *= SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
    SOC_Estimator_B.Kk1_h[2] *= SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;

    /* MATLAB Function: '<S9>/updatePk1' incorporates:
     *  Product: '<S9>/Product5'
     */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 1; SOC_Estimator_B.i++) {
      for (SOC_Estimator_B.iAcol = 0; SOC_Estimator_B.iAcol < 3;
           SOC_Estimator_B.iAcol++) {
        SOC_Estimator_B.d_k = 2 - SOC_Estimator_B.iAcol;
        if (SOC_Estimator_B.d_k - 1 >= 0) {
          memset(&SOC_Estimator_B.Gain_l[(SOC_Estimator_B.iAcol << 2) + 1], 0,
                 (uint32_t)SOC_Estimator_B.d_k * sizeof(float));
        }
      }

      errorCondition = (SOC_Estimator_B.Gain_l[0] == 0.0F);
      if (!errorCondition) {
        errorCondition = (SOC_Estimator_B.Gain_l[4] == 0.0F);
      }

      if (!errorCondition) {
        errorCondition = (SOC_Estimator_B.Gain_l[8] == 0.0F);
      }

      if (!errorCondition) {
        SOC_Estimator_B.x[0] = SOC_Estimator_B.Kk1_h[0];
        SOC_Estimator_B.x[1] = SOC_Estimator_B.Kk1_h[1];
        SOC_Estimator_B.x[2] = SOC_Estimator_B.Kk1_h[2];
        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = 0.0F;
        SOC_Estimator_B.uDLookupTable = 1.29246971E-26F;
        for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k < 3;
             SOC_Estimator_B.d_k++) {
          SOC_Estimator_B.iAcol = 3 * SOC_Estimator_B.d_k;
          SOC_Estimator_B.t = SOC_Estimator_B.x[SOC_Estimator_B.d_k];
          for (SOC_Estimator_B.rtb_MathFunction_tmp = 0;
               SOC_Estimator_B.rtb_MathFunction_tmp < SOC_Estimator_B.d_k;
               SOC_Estimator_B.rtb_MathFunction_tmp++) {
            SOC_Estimator_B.t -=
              SOC_Estimator_B.Gain_l[SOC_Estimator_B.rtb_MathFunction_tmp +
              SOC_Estimator_B.iAcol] *
              SOC_Estimator_B.x[SOC_Estimator_B.rtb_MathFunction_tmp];
          }

          SOC_Estimator_B.t /= SOC_Estimator_B.Gain_l[SOC_Estimator_B.d_k +
            SOC_Estimator_B.iAcol];
          SOC_Estimator_B.x[SOC_Estimator_B.d_k] = SOC_Estimator_B.t;
          SOC_Estimator_B.absxk = fabsf(SOC_Estimator_B.t);
          if (SOC_Estimator_B.absxk > SOC_Estimator_B.uDLookupTable) {
            SOC_Estimator_B.t = SOC_Estimator_B.uDLookupTable /
              SOC_Estimator_B.absxk;
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp * SOC_Estimator_B.t *
              SOC_Estimator_B.t + 1.0F;
            SOC_Estimator_B.uDLookupTable = SOC_Estimator_B.absxk;
          } else {
            SOC_Estimator_B.t = SOC_Estimator_B.absxk /
              SOC_Estimator_B.uDLookupTable;
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp += SOC_Estimator_B.t *
              SOC_Estimator_B.t;
          }
        }

        SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
          SOC_Estimator_B.uDLookupTable * sqrtf
          (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp);
        if (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp < 1.0F) {
          SOC_Estimator_B.uDLookupTable = sqrtf(1.0F -
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp *
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp);
          SOC_Estimator_B.t = fabsf(SOC_Estimator_B.x[2]);
          if (SOC_Estimator_B.t == 0.0F) {
            SOC_Estimator_B.b_c[2] = 1.0F;
            SOC_Estimator_B.s[2] = 0.0F;
          } else {
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
              SOC_Estimator_B.uDLookupTable + SOC_Estimator_B.t;
            SOC_Estimator_B.uDLookupTable /=
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.t = SOC_Estimator_B.x[2] /
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.absxk = rt_hypotf(SOC_Estimator_B.uDLookupTable,
              fabsf(SOC_Estimator_B.t));
            SOC_Estimator_B.b_c[2] = SOC_Estimator_B.uDLookupTable /
              SOC_Estimator_B.absxk;
            SOC_Estimator_B.uDLookupTable /= SOC_Estimator_B.uDLookupTable;
            SOC_Estimator_B.s[2] = SOC_Estimator_B.uDLookupTable *
              SOC_Estimator_B.t / SOC_Estimator_B.absxk;
            SOC_Estimator_B.uDLookupTable *= SOC_Estimator_B.absxk *
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
          }

          SOC_Estimator_B.x[2] = 0.0F;
          SOC_Estimator_B.t = fabsf(SOC_Estimator_B.x[1]);
          if (SOC_Estimator_B.t == 0.0F) {
            SOC_Estimator_B.b_c[1] = 1.0F;
            SOC_Estimator_B.s[1] = 0.0F;
          } else if (SOC_Estimator_B.uDLookupTable == 0.0F) {
            SOC_Estimator_B.b_c[1] = 0.0F;
            SOC_Estimator_B.s[1] = 1.0F;
            SOC_Estimator_B.uDLookupTable = SOC_Estimator_B.x[1];
          } else {
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
              SOC_Estimator_B.uDLookupTable + SOC_Estimator_B.t;
            SOC_Estimator_B.uDLookupTable /=
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.t = SOC_Estimator_B.x[1] /
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.absxk = rt_hypotf(SOC_Estimator_B.uDLookupTable,
              fabsf(SOC_Estimator_B.t));
            SOC_Estimator_B.b_c[1] = SOC_Estimator_B.uDLookupTable /
              SOC_Estimator_B.absxk;
            SOC_Estimator_B.uDLookupTable /= SOC_Estimator_B.uDLookupTable;
            SOC_Estimator_B.s[1] = SOC_Estimator_B.uDLookupTable *
              SOC_Estimator_B.t / SOC_Estimator_B.absxk;
            SOC_Estimator_B.uDLookupTable *= SOC_Estimator_B.absxk *
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
          }

          SOC_Estimator_B.x[1] = 0.0F;
          SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = fabsf
            (SOC_Estimator_B.uDLookupTable);
          SOC_Estimator_B.t = fabsf(SOC_Estimator_B.x[0]);
          if (SOC_Estimator_B.t == 0.0F) {
            SOC_Estimator_B.b_c[0] = 1.0F;
            SOC_Estimator_B.s[0] = 0.0F;
          } else if (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp == 0.0F) {
            SOC_Estimator_B.b_c[0] = 0.0F;
            SOC_Estimator_B.s[0] = 1.0F;
          } else {
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp += SOC_Estimator_B.t;
            SOC_Estimator_B.uDLookupTable /=
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.t = SOC_Estimator_B.x[0] /
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp;
            SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = fabsf
              (SOC_Estimator_B.uDLookupTable);
            SOC_Estimator_B.absxk = rt_hypotf
              (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp, fabsf
               (SOC_Estimator_B.t));
            SOC_Estimator_B.b_c[0] = SOC_Estimator_B.ImpSel_InsertedFor_CellTemp
              / SOC_Estimator_B.absxk;
            SOC_Estimator_B.s[0] = SOC_Estimator_B.uDLookupTable /
              SOC_Estimator_B.ImpSel_InsertedFor_CellTemp * SOC_Estimator_B.t /
              SOC_Estimator_B.absxk;
          }

          SOC_Estimator_B.x[0] = 0.0F;
          for (SOC_Estimator_B.rtb_MathFunction_tmp = 0;
               SOC_Estimator_B.rtb_MathFunction_tmp < 3;
               SOC_Estimator_B.rtb_MathFunction_tmp++) {
            for (SOC_Estimator_B.d_k = SOC_Estimator_B.rtb_MathFunction_tmp + 1;
                 SOC_Estimator_B.d_k >= 1; SOC_Estimator_B.d_k--) {
              SOC_Estimator_B.absxk = SOC_Estimator_B.s[SOC_Estimator_B.d_k - 1];
              SOC_Estimator_B.iAcol = (3 * SOC_Estimator_B.rtb_MathFunction_tmp
                + SOC_Estimator_B.d_k) - 1;
              SOC_Estimator_B.uDLookupTable =
                SOC_Estimator_B.Gain_l[SOC_Estimator_B.iAcol];
              SOC_Estimator_B.b_c_c = SOC_Estimator_B.b_c[SOC_Estimator_B.d_k -
                1];
              SOC_Estimator_B.t =
                SOC_Estimator_B.x[SOC_Estimator_B.rtb_MathFunction_tmp];
              SOC_Estimator_B.Gain_l[SOC_Estimator_B.iAcol] =
                SOC_Estimator_B.b_c_c * SOC_Estimator_B.uDLookupTable -
                SOC_Estimator_B.absxk * SOC_Estimator_B.t;
              SOC_Estimator_B.x[SOC_Estimator_B.rtb_MathFunction_tmp] =
                SOC_Estimator_B.b_c_c * SOC_Estimator_B.t +
                SOC_Estimator_B.absxk * SOC_Estimator_B.uDLookupTable;
            }
          }
        }
      }
    }

    /* End of MATLAB Function: '<S9>/updatePk1' */

    /* Update for Delay: '<S10>/Delay' incorporates:
     *  SignalConversion generated from: '<S10>/Delay'
     */
    SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].icLoad = false;
    SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[0] =
      SOC_Estimator_B.Switch_j;
    SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].Delay_DSTATE[2] =
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;

    /* Update for UnitDelay: '<S8>/Unit Delay - P1' */
    for (SOC_Estimator_B.i = 0; SOC_Estimator_B.i < 9; SOC_Estimator_B.i++) {
      SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].
        UnitDelayP1_DSTATE[SOC_Estimator_B.i] =
        SOC_Estimator_B.Gain_l[SOC_Estimator_B.i];
    }

    /* End of Update for UnitDelay: '<S8>/Unit Delay - P1' */

    /* Update for UnitDelay: '<S3>/Unit Delay' */
    SOC_Estimator_DW.CoreSubsys[SOC_Estimator_B.ForEach_itr].UnitDelay_DSTATE =
      SOC_Estimator_B.Add_l;

    /* ForEachSliceAssignment generated from: '<S3>/ForEachcounter' */
    SOC_Estimator_B.ImpAsg_InsertedFor_ForEachc[SOC_Estimator_B.ForEach_itr] =
      SOC_Estimator_B.ForEach_itr;

    /* ForEachSliceAssignment generated from: '<S3>/SOC' */
    SOC_Estimator_Y.SOC_KALMAN[SOC_Estimator_B.ForEach_itr] =
      SOC_Estimator_B.Add_l;

    /* ForEachSliceAssignment generated from: '<S3>/R0' incorporates:
     *  Reshape: '<S8>/Reshape'
     *  SignalConversion generated from: '<S10>/Delay'
     */
    SOC_Estimator_Y.R0[SOC_Estimator_B.ForEach_itr] =
      SOC_Estimator_B.rtb_TmpSignalConversionAtDela_k;

    /* UnitDelay: '<S1>/Unit Delay2' incorporates:
     *  ForEachSliceSelector generated from: '<S3>/CellVoltage'
     */
    SOC_Estimator_B.ImpSel_InsertedFor_CellTemp =
      SOC_Estimator_DW.UnitDelay2_DSTATE[SOC_Estimator_B.ForEach_itr];

    /* ForEachSliceAssignment generated from: '<S3>/KalmanActivation' incorporates:
     *  Constant: '<S3>/Constant'
     *  Constant: '<S3>/Constant2'
     *  Constant: '<S3>/Constant3'
     *  Constant: '<S3>/Constant4'
     *  ForEachSliceSelector generated from: '<S3>/CellVoltage'
     *  Inport: '<Root>/FullCharge'
     *  Logic: '<S3>/Logical Operator'
     *  Logic: '<S3>/Logical Operator1'
     *  RelationalOperator: '<S3>/Relational Operator'
     *  RelationalOperator: '<S3>/Relational Operator1'
     *  RelationalOperator: '<S3>/Relational Operator2'
     *  RelationalOperator: '<S3>/Relational Operator3'
     *  UnitDelay: '<S1>/Unit Delay2'
     *  UnitDelay: '<S5>/Unit Delay1'
     */
    SOC_Estimator_Y.Kalman_enabled[SOC_Estimator_B.ForEach_itr] =
      ((VoltageInvalide != SOC_Estimator_B.ImpSel_InsertedFor_CellTemp) &&
       ((LowKnee < SOC_Estimator_B.ImpSel_InsertedFor_CellTemp) ||
        (SOC_Estimator_B.ImpSel_InsertedFor_CellTemp > HighKnee) ||
        SOC_Estimator_U.FullCharge || (SOC_Estimator_DW.UnitDelay1_DSTATE <=
         0.0F)));
  }

  /* End of Outputs for SubSystem: '<S1>/Subsystem' */

  /* Reshape: '<S1>/Reshape' */
  rtb_Reshape_i_0 = &SOC_Estimator_Y.SOC_KALMAN[0];

  /* DataTypeConversion: '<S1>/Data Type Conversion2' incorporates:
   *  Constant: '<S1>/Constant3'
   */
  SOC_Estimator_B.Switch = StartCondit;

  /* DataTypeConversion: '<S1>/Data Type Conversion3' incorporates:
   *  Constant: '<S1>/Constant4'
   */
  SOC_Estimator_B.ImpSel_InsertedFor_CellTemp = EndCondit;

  /* S-Function (S_funcMeanMaxMin): '<S1>/S_funcMeanMaxMin' */
  MeanMaxMin((float*)&rtb_Reshape_i_0[0], SOC_Estimator_B.Switch,
             SOC_Estimator_B.ImpSel_InsertedFor_CellTemp,
             &SOC_Estimator_B.S_funcMeanMaxMin[0]);

  /* UnitDelay: '<S31>/Unit Delay' */
  errorCondition = SOC_Estimator_Y.IsLastIterDone;

  /* RelationalOperator: '<S1>/Relational Operator1' incorporates:
   *  Constant: '<S1>/Constant1'
   *  ForEachSliceAssignment generated from: '<S3>/ForEachcounter'
   *  MATLAB Function: '<S1>/MATLAB Function'
   *  UnitDelay: '<S31>/Unit Delay'
   */
  SOC_Estimator_Y.IsLastIterDone =
    (SOC_Estimator_B.ImpAsg_InsertedFor_ForEachc[NumberOfCells - 1] ==
     NumberOfCells - 1);

  /* Logic: '<S31>/Logical Operator' incorporates:
   *  Logic: '<S31>/Logical Operator1'
   *  UnitDelay: '<S31>/Unit Delay'
   */
  errorCondition = (errorCondition && (!SOC_Estimator_Y.IsLastIterDone));

  /* Switch: '<S7>/Switch1' incorporates:
   *  Switch: '<S7>/Switch5'
   *  UnitDelay: '<S7>/Unit Delay1'
   *  UnitDelay: '<S7>/Unit Delay6'
   */
  if (SOC_Estimator_DW.UnitDelay6_DSTATE > 0.0) {
    /* Switch: '<S7>/Switch5' */
    if (errorCondition) {
      /* UnitDelay: '<S7>/Unit Delay1' incorporates:
       *  MinMax: '<S7>/MinMax2'
       *  UnitDelay: '<S7>/Unit Delay2'
       */
      SOC_Estimator_Y.SOC_KALMAN_Min = fminf(SOC_Estimator_B.S_funcMeanMaxMin[0],
        SOC_Estimator_DW.UnitDelay2_DSTATE_f);
    } else {
      /* UnitDelay: '<S7>/Unit Delay1' incorporates:
       *  MinMax: '<S7>/MinMax'
       */
      SOC_Estimator_Y.SOC_KALMAN_Min = fminf(SOC_Estimator_Y.SOC_KALMAN_Min,
        SOC_Estimator_B.S_funcMeanMaxMin[0]);
    }
  } else {
    SOC_Estimator_Y.SOC_KALMAN_Min = SOC_Estimator_B.S_funcMeanMaxMin[0];
  }

  /* End of Switch: '<S7>/Switch1' */

  /* Switch: '<S7>/Switch2' incorporates:
   *  Switch: '<S7>/Switch4'
   *  UnitDelay: '<S7>/Unit Delay4'
   *  UnitDelay: '<S7>/Unit Delay7'
   */
  if (SOC_Estimator_DW.UnitDelay7_DSTATE > 0.0) {
    /* Switch: '<S7>/Switch4' */
    if (errorCondition) {
      /* UnitDelay: '<S7>/Unit Delay4' incorporates:
       *  MinMax: '<S7>/MinMax3'
       *  UnitDelay: '<S7>/Unit Delay3'
       */
      SOC_Estimator_Y.SOC_KALMAN_Max = fmaxf(SOC_Estimator_B.S_funcMeanMaxMin[1],
        SOC_Estimator_DW.UnitDelay3_DSTATE_c);
    } else {
      /* UnitDelay: '<S7>/Unit Delay4' incorporates:
       *  MinMax: '<S7>/MinMax1'
       */
      SOC_Estimator_Y.SOC_KALMAN_Max = fmaxf(SOC_Estimator_Y.SOC_KALMAN_Max,
        SOC_Estimator_B.S_funcMeanMaxMin[1]);
    }
  } else {
    SOC_Estimator_Y.SOC_KALMAN_Max = SOC_Estimator_B.S_funcMeanMaxMin[1];
  }

  /* End of Switch: '<S7>/Switch2' */

  /* Outport: '<Root>/High_Delta_MinMax' incorporates:
   *  Constant: '<S30>/Constant1'
   *  RelationalOperator: '<S30>/Relational Operator1'
   *  Sum: '<S30>/Add'
   *  UnitDelay: '<S7>/Unit Delay1'
   *  UnitDelay: '<S7>/Unit Delay4'
   */
  SOC_Estimator_Y.High_Delta_MinMax = (SOC_Estimator_Y.SOC_KALMAN_Max -
    SOC_Estimator_Y.SOC_KALMAN_Min >= Delta_Min_Max);

  /* Switch: '<S7>/Switch3' incorporates:
   *  UnitDelay: '<S7>/Unit Delay5'
   *  UnitDelay: '<S7>/Unit Delay8'
   */
  if (SOC_Estimator_DW.UnitDelay8_DSTATE > 0.0) {
    /* Switch: '<S7>/Switch6' */
    if (errorCondition) {
      /* UnitDelay: '<S7>/Unit Delay5' incorporates:
       *  Constant: '<S32>/Constant2'
       *  Product: '<S32>/Divide'
       *  Sum: '<S32>/Add'
       *  UnitDelay: '<S7>/Unit Delay9'
       */
      SOC_Estimator_Y.SOC_KALMAN_Mean = (SOC_Estimator_B.S_funcMeanMaxMin[2] +
        SOC_Estimator_DW.UnitDelay9_DSTATE) / 2.0F;
    } else {
      /* UnitDelay: '<S7>/Unit Delay5' incorporates:
       *  Constant: '<S33>/Constant2'
       *  Product: '<S33>/Divide'
       *  Sum: '<S33>/Add'
       */
      SOC_Estimator_Y.SOC_KALMAN_Mean = (SOC_Estimator_Y.SOC_KALMAN_Mean +
        SOC_Estimator_B.S_funcMeanMaxMin[2]) / 2.0F;
    }

    /* End of Switch: '<S7>/Switch6' */
  } else {
    SOC_Estimator_Y.SOC_KALMAN_Mean = SOC_Estimator_B.S_funcMeanMaxMin[2];
  }

  /* End of Switch: '<S7>/Switch3' */

  /* Sum: '<S1>/Add' incorporates:
   *  Abs: '<S1>/Abs'
   *  Sum: '<S1>/Add1'
   *  UnitDelay: '<S1>/Unit Delay1'
   *  UnitDelay: '<S1>/Unit Delay4'
   *  UnitDelay: '<S7>/Unit Delay5'
   */
  SOC_Estimator_B.Add_l = fabsf(SOC_Estimator_DW.UnitDelay4_DSTATE_k -
    SOC_Estimator_Y.SOC_KALMAN_Mean) + SOC_Estimator_DW.UnitDelay1_DSTATE_e;

  /* RelationalOperator: '<S1>/Relational Operator3' incorporates:
   *  Constant: '<S1>/Constant7'
   *  Constant: '<S1>/Constant9'
   *  Sum: '<S1>/Add3'
   */
  errorCondition = (SOC_Estimator_B.Add_l >= SwitchOnSoc - SwitchOffSoc);

  /* Sum: '<S1>/Add2' incorporates:
   *  Switch: '<S1>/Switch'
   *  UnitDelay: '<S1>/Unit Delay5'
   */
  SOC_Estimator_Y.NumberOfcycle += (float)errorCondition;

  /* Gain: '<S1>/Gain' incorporates:
   *  Lookup_n-D: '<S1>/1-D Lookup Table'
   *  Sum: '<S1>/Add2'
   *  UnitDelay: '<S1>/Unit Delay5'
   *  UnitDelay: '<S1>/Unit Delay6'
   */
  SOC_Estimator_DW.UnitDelay6_DSTATE_j = 2.6F * look1_iflf_binlxpw
    (SOC_Estimator_Y.NumberOfcycle, SOC_Estimator_ConstP.uDLookupTable_bp01Data,
     SOC_Estimator_ConstP.uDLookupTable_tableData, 6U);

  /* Switch: '<S1>/Switch1' incorporates:
   *  Constant: '<S1>/Constant8'
   *  UnitDelay: '<S1>/Unit Delay1'
   */
  if (errorCondition) {
    SOC_Estimator_DW.UnitDelay1_DSTATE_e = 0.0F;
  } else {
    SOC_Estimator_DW.UnitDelay1_DSTATE_e = SOC_Estimator_B.Add_l;
  }

  /* End of Switch: '<S1>/Switch1' */
  for (SOC_Estimator_B.d_k = 0; SOC_Estimator_B.d_k <= ((NumberOfCells / 4) << 2)
       - 4; SOC_Estimator_B.d_k += 4) {
    /* Gain: '<S1>/Gain1' incorporates:
     *  DataTypeConversion: '<S1>/Data Type Conversion1'
     *  Inport: '<Root>/CellVoltage'
     *  UnitDelay: '<S1>/Unit Delay2'
     */
    _mm_storeu_ps(&SOC_Estimator_DW.UnitDelay2_DSTATE[SOC_Estimator_B.d_k],
                  _mm_mul_ps(_mm_set1_ps(0.001F), _mm_set_ps((float)
      SOC_Estimator_U.CellVoltage[SOC_Estimator_B.d_k + 3], (float)
      SOC_Estimator_U.CellVoltage[SOC_Estimator_B.d_k + 2], (float)
      SOC_Estimator_U.CellVoltage[SOC_Estimator_B.d_k + 1], (float)
      SOC_Estimator_U.CellVoltage[SOC_Estimator_B.d_k])));

    /* Sum: '<S4>/Add1' incorporates:
     *  Constant: '<S4>/Constant10'
     *  Inport: '<Root>/CellTemperature'
     *  UnitDelay: '<S1>/Unit Delay3'
     */
    _mm_storeu_ps(&SOC_Estimator_DW.UnitDelay3_DSTATE[SOC_Estimator_B.d_k],
                  _mm_add_ps(_mm_loadu_ps
      (&SOC_Estimator_U.CellTemperature[SOC_Estimator_B.d_k]), _mm_set1_ps
      (273.15F)));
  }

  /* Gain: '<S1>/Gain1' incorporates:
   *  Constant: '<S4>/Constant10'
   *  DataTypeConversion: '<S1>/Data Type Conversion1'
   *  Inport: '<Root>/CellTemperature'
   *  Inport: '<Root>/CellVoltage'
   *  Sum: '<S4>/Add1'
   *  UnitDelay: '<S1>/Unit Delay2'
   *  UnitDelay: '<S1>/Unit Delay3'
   */
  for (SOC_Estimator_B.d_k = (NumberOfCells / 4) << 2; SOC_Estimator_B.d_k <
       NumberOfCells; SOC_Estimator_B.d_k++) {
    SOC_Estimator_DW.UnitDelay2_DSTATE[SOC_Estimator_B.d_k] = 0.001F * (float)
      SOC_Estimator_U.CellVoltage[SOC_Estimator_B.d_k];
    SOC_Estimator_DW.UnitDelay3_DSTATE[SOC_Estimator_B.d_k] =
      SOC_Estimator_U.CellTemperature[SOC_Estimator_B.d_k] + 273.15F;
  }

  /* Gain: '<S5>/Gain' incorporates:
   *  Inport: '<Root>/Current'
   *  UnitDelay: '<S5>/Unit Delay1'
   */
  SOC_Estimator_DW.UnitDelay1_DSTATE = 0.001F * (float)SOC_Estimator_U.Current;

  /* Update for UnitDelay: '<S6>/Unit Delay1' incorporates:
   *  Constant: '<S6>/Constant'
   */
  SOC_Estimator_DW.UnitDelay1_DSTATE_a = true;

  /* Update for UnitDelay: '<S7>/Unit Delay2' */
  SOC_Estimator_DW.UnitDelay2_DSTATE_f = SOC_Estimator_B.S_funcMeanMaxMin[0];

  /* Update for UnitDelay: '<S7>/Unit Delay6' incorporates:
   *  Constant: '<S7>/Constant2'
   */
  SOC_Estimator_DW.UnitDelay6_DSTATE = 1.0;

  /* Update for UnitDelay: '<S7>/Unit Delay3' */
  SOC_Estimator_DW.UnitDelay3_DSTATE_c = SOC_Estimator_B.S_funcMeanMaxMin[1];

  /* Update for UnitDelay: '<S7>/Unit Delay7' incorporates:
   *  Constant: '<S7>/Constant3'
   */
  SOC_Estimator_DW.UnitDelay7_DSTATE = 1.0;

  /* Update for UnitDelay: '<S7>/Unit Delay9' */
  SOC_Estimator_DW.UnitDelay9_DSTATE = SOC_Estimator_B.S_funcMeanMaxMin[2];

  /* Update for UnitDelay: '<S7>/Unit Delay8' incorporates:
   *  Constant: '<S7>/Constant4'
   */
  SOC_Estimator_DW.UnitDelay8_DSTATE = 1.0;

  /* Update for UnitDelay: '<S1>/Unit Delay4' incorporates:
   *  UnitDelay: '<S7>/Unit Delay5'
   */
  SOC_Estimator_DW.UnitDelay4_DSTATE_k = SOC_Estimator_Y.SOC_KALMAN_Mean;
}

/* Model initialize function */
void SOC_Estimator_initialize(void)
{
  {
    int32_t ForEach_itr;
    int32_t i;

    /* SystemInitialize for Iterator SubSystem: '<S1>/Subsystem' */
    for (ForEach_itr = 0; ForEach_itr < NumberOfCells; ForEach_itr++) {
      /* InitializeConditions for Delay: '<S10>/Delay' */
      SOC_Estimator_DW.CoreSubsys[ForEach_itr].icLoad = true;

      /* InitializeConditions for UnitDelay: '<S8>/Unit Delay - P1' */
      for (i = 0; i < 9; i++) {
        SOC_Estimator_DW.CoreSubsys[ForEach_itr].UnitDelayP1_DSTATE[i] =
          SOC_Estimator_ConstP.UnitDelayP1_InitialCondition[i];
      }

      /* End of InitializeConditions for UnitDelay: '<S8>/Unit Delay - P1' */

      /* SystemInitialize for Iterator SubSystem: '<S11>/State function' */
      for (i = 0; i < 7; i++) {
        /* Start for Probe: '<S26>/Probe' */
        SOC_Estimator_B.CoreSubsys[ForEach_itr].CoreSubsys[i].Probe[0] = 1.0F;
        SOC_Estimator_B.CoreSubsys[ForEach_itr].CoreSubsys[i].Probe[1] = 0.0F;
      }

      /* End of SystemInitialize for SubSystem: '<S11>/State function' */
    }

    /* End of SystemInitialize for SubSystem: '<S1>/Subsystem' */
  }
}

/* Model terminate function */
void SOC_Estimator_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
