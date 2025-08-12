/*
 * File: SOC_Estimator_data.c
 *
 * Code generated for Simulink model 'SOC_Estimator'.
 *
 * Model version                  : 1.166
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Mon Jul  7 18:44:11 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "SOC_Estimator.h"

/* Invariant block signals (default storage) */
const ConstB_SOC_Estimator_T SOC_Estimator_ConstB = {
  /* Start of '<S3>/CoreSubsys' */
  {
    0.7F,                              /* '<S19>/Switch1' */

    { 0.001F, 0.0F, 0.0F, 0.0F, 0.001F, 0.0F, 0.0F, 0.0F, 0.001F }/* '<S20>/Switch1' */
  }
  /* End of '<S3>/CoreSubsys' */
};

/* Constant parameters (default storage) */
const ConstP_SOC_Estimator_T SOC_Estimator_ConstP = {
  /* Pooled Parameter (Expression: single(Wm))
   * Referenced by:
   *   '<S17>/Constant'
   *   '<S18>/Constant'
   */
  { 0.0F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F,
    0.166666672F },

  /* Expression: single(C1_mat)
   * Referenced by: '<S26>/Constant'
   */
  { 427.089325F, 427.089325F, 520.731F, 567.061F, 618.501343F, 649.00946F,
    687.740356F, 720.090576F, 747.039856F, 769.389282F, 769.389282F, 427.089325F,
    427.089325F, 520.731F, 567.061F, 618.501343F, 649.00946F, 687.740356F,
    720.090576F, 747.039856F, 769.389282F, 769.389282F, 427.089325F, 427.089325F,
    520.731F, 567.061F, 618.501343F, 649.00946F, 687.740356F, 720.090576F,
    747.039856F, 769.389282F, 769.389282F },

  /* Expression: single(ModuleType1.R1_matCell)
   * Referenced by: '<S26>/R1'
   */
  { 0.075F, 0.075F, 0.0487F, 0.0492F, 0.0367F, 0.0317F, 0.0312F, 0.0287F,
    0.0351F, 0.028F, 0.028F, 0.075F, 0.075F, 0.0487F, 0.0492F, 0.0367F, 0.0317F,
    0.0312F, 0.0287F, 0.0351F, 0.028F, 0.028F, 0.075F, 0.075F, 0.0487F, 0.0492F,
    0.0367F, 0.0317F, 0.0312F, 0.0287F, 0.0351F, 0.028F, 0.028F },

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  { 0.0F, 0.1F, 0.2F, 0.3F, 0.4F, 0.5F, 0.6F, 0.7F, 0.8F, 0.9F, 1.0F },

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  { 283.0F, 298.0F, 305.0F },

  /* Expression: single(ModuleType1.V0_matCell)
   * Referenced by: '<S24>/OCV Table'
   */
  { 2.4F, 3.1914F, 3.2353F, 3.2765F, 3.2972F, 3.3023F, 3.3126F, 3.3152F, 3.341F,
    3.3488F, 3.5112F, 2.4F, 3.1914F, 3.2353F, 3.2765F, 3.2972F, 3.3023F, 3.3126F,
    3.3152F, 3.341F, 3.3488F, 3.5112F, 2.4F, 3.1914F, 3.2353F, 3.2765F, 3.2972F,
    3.3023F, 3.3126F, 3.3152F, 3.341F, 3.3488F, 3.5112F },

  /* Expression: single(diag(Wc))
   * Referenced by: '<S11>/Constant'
   */
  { 2.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F,
    0.0F, 0.0F, 0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F,
    0.166666672F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F, 0.0F,
    0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.0F, 0.166666672F },

  /* Pooled Parameter (Expression: single(Wc))
   * Referenced by:
   *   '<S19>/Constant'
   *   '<S20>/Constant'
   */
  { 2.0F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F, 0.166666672F,
    0.166666672F },

  /* Computed Parameter: UnitDelayP1_InitialCondition
   * Referenced by: '<S8>/Unit Delay - P1'
   */
  { 0.00316227763F, 0.0F, 0.0F, 0.0F, 0.00316227763F, 0.0F, 0.0F, 0.0F, 1.0F },

  /* Expression: single([1 0.95 0.90 0.80 0.70 0.60 0.50])
   * Referenced by: '<S1>/1-D Lookup Table'
   */
  { 1.0F, 0.95F, 0.9F, 0.8F, 0.7F, 0.6F, 0.5F },

  /* Computed Parameter: uDLookupTable_bp01Data
   * Referenced by: '<S1>/1-D Lookup Table'
   */
  { 0.0F, 500.0F, 1000.0F, 2000.0F, 3000.0F, 4000.0F, 5000.0F },

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  { 10U, 2U }
};

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
