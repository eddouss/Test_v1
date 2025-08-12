/*
 * File: SOC_Hybride_cellul_data.c
 *
 * Code generated for Simulink model 'SOC_Hybride_cellul'.
 *
 * Model version                  : 1.40
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Tue Jun 17 19:42:42 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "SOC_Hybride_cellul.h"

/* Invariant block signals (default storage) */
const ConstB rtConstB = {
  /* Start of '<S1>/CoreSubsys' */
  {
    0.0F,                              /* '<S16>/Conversion' */

    /* Start of '<S20>/CoreSubsys' */
    {
      0.0F                             /* '<S26>/Conversion' */
    }
    /* End of '<S20>/CoreSubsys' */
  }
  /* End of '<S1>/CoreSubsys' */
};

/* Constant parameters (default storage) */
const ConstP rtConstP = {
  /* Expression: Q
   * Referenced by: '<S10>/MATLAB Function'
   */
  { 0.0001, 0.0, 0.0, 0.0, 0.0001, 0.0, 0.0, 0.0, 0.0001 },

  /* Pooled Parameter (Expression: Wc)
   * Referenced by:
   *   '<S10>/MATLAB Function'
   *   '<S10>/updatePy'
   */
  { 2.0, 0.16666666666666666, 0.16666666666666666, 0.16666666666666666,
    0.16666666666666666, 0.16666666666666666, 0.16666666666666666 },

  /* Pooled Parameter (Expression: single(Wm))
   * Referenced by:
   *   '<S19>/Constant'
   *   '<S20>/Constant'
   */
  { 0.0F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F,
    0.166666672F },

  /* Expression: single(ModuleType1.V0_matCell)
   * Referenced by: '<S23>/OCV Table'
   */
  { 2.4F, 2.9F, 3.1F, 3.2F, 3.25F, 3.28F, 3.3F, 3.32F, 3.35F, 3.45F, 3.55F, 2.5F,
    3.0F, 3.2F, 3.25F, 3.3F, 3.33F, 3.35F, 3.38F, 3.4F, 3.5F, 3.6F, 2.6F, 3.1F,
    3.25F, 3.3F, 3.35F, 3.38F, 3.4F, 3.43F, 3.45F, 3.55F, 3.65F },

  /* Pooled Parameter (Expression: single(ModuleType1.SOC_vecCell))
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  { 0.0F, 0.1F, 0.2F, 0.3F, 0.4F, 0.5F, 0.6F, 0.7F, 0.8F, 0.9F, 1.0F },

  /* Pooled Parameter (Expression: single(ModuleType1.T_vecCell))
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  { 283.0F, 298.0F, 305.0F },

  /* Expression: single(ModuleType1.R1_matCell)
   * Referenced by: '<S25>/R1'
   */
  { 0.0005F, 0.00048F, 0.00045F, 0.00044F, 0.00043F, 0.00042F, 0.0004F, 0.00043F,
    0.00045F, 0.00048F, 0.0005F, 0.0004F, 0.00038F, 0.00035F, 0.00034F, 0.00033F,
    0.00031F, 0.0003F, 0.00033F, 0.00035F, 0.00038F, 0.0004F, 0.00035F, 0.00033F,
    0.0003F, 0.00029F, 0.00028F, 0.00027F, 0.00025F, 0.00028F, 0.0003F, 0.00033F,
    0.00035F },

  /* Expression: single(C1_mat)
   * Referenced by: '<S25>/C1'
   */
  { 9000.0F, 9250.0F, 9500.0F, 9750.0F, 10000.0F, 10250.0F, 10500.0F, 10750.0F,
    11000.0F, 11500.0F, 12000.0F, 10000.0F, 10500.0F, 11000.0F, 11500.0F,
    12000.0F, 12500.0F, 13000.0F, 13500.0F, 14000.0F, 14500.0F, 15000.0F,
    10500.0F, 10750.0F, 11000.0F, 11250.0F, 11500.0F, 11750.0F, 12000.0F,
    12250.0F, 12500.0F, 12750.0F, 13000.0F },

  /* Expression: single(diag(Wc))
   * Referenced by: '<S10>/Constant'
   */
  { 2.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F,
    0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F },

  /* Computed Parameter: UnitDelayP_InitialCondition
   * Referenced by: '<S7>/Unit Delay - P'
   */
  { 0.00316227763F, 0.0F, 0.0F, 0.0F, 0.00316227763F, 0.0F, 0.0F, 0.0F, 1.0F },

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  { 10U, 2U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
