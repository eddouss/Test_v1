/*
 * File: SOC_CC.c
 *
 * Code generated for Simulink model 'SOC_CC'.
 *
 * Model version                  : 1.5
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Wed May 21 22:49:11 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "SOC_CC.h"

/* Block signals and states (default storage) */
DW rtDW;

/* External inputs (root inport signals with default storage) */
ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
ExtY rtY;

/* Real-time model */
static RT_MODEL rtM_;
RT_MODEL *const rtM = &rtM_;

/* Model step function */
void SOC_CC_step(void)
{
  /* Outputs for Iterator SubSystem: '<Root>/SOC_CC' incorporates:
   *  ForEach: '<S1>/For Each'
   */
  /* DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  ForEachSliceSelector generated from: '<S1>/SOC0'
   *  Inport: '<Root>/SOC0'
   */
  if (rtDW.CoreSubsys[0].Integrator_IC_LOADING != 0) {
    rtDW.CoreSubsys[0].Integrator_DSTATE = rtU.SOC0[0];
  }

  /* Saturate: '<S1>/Saturation' incorporates:
   *  DiscreteIntegrator: '<S3>/Integrator'
   */
  if (rtDW.CoreSubsys[0].Integrator_DSTATE > 1.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[0] = 1.0F;
  } else if (rtDW.CoreSubsys[0].Integrator_DSTATE < 0.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[0] = 0.0F;
  } else {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[0] = rtDW.CoreSubsys[0].Integrator_DSTATE;
  }

  /* Update for DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Current1'
   */
  rtDW.CoreSubsys[0].Integrator_IC_LOADING = 0U;
  rtDW.CoreSubsys[0].Integrator_DSTATE += 9.92063519E-7F * rtU.Current1;

  /* DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  ForEachSliceSelector generated from: '<S1>/SOC0'
   *  Inport: '<Root>/SOC0'
   */
  if (rtDW.CoreSubsys[1].Integrator_IC_LOADING != 0) {
    rtDW.CoreSubsys[1].Integrator_DSTATE = rtU.SOC0[1];
  }

  /* Saturate: '<S1>/Saturation' incorporates:
   *  DiscreteIntegrator: '<S3>/Integrator'
   */
  if (rtDW.CoreSubsys[1].Integrator_DSTATE > 1.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[1] = 1.0F;
  } else if (rtDW.CoreSubsys[1].Integrator_DSTATE < 0.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[1] = 0.0F;
  } else {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[1] = rtDW.CoreSubsys[1].Integrator_DSTATE;
  }

  /* Update for DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Current1'
   */
  rtDW.CoreSubsys[1].Integrator_IC_LOADING = 0U;
  rtDW.CoreSubsys[1].Integrator_DSTATE += 9.92063519E-7F * rtU.Current1;

  /* DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  ForEachSliceSelector generated from: '<S1>/SOC0'
   *  Inport: '<Root>/SOC0'
   */
  if (rtDW.CoreSubsys[2].Integrator_IC_LOADING != 0) {
    rtDW.CoreSubsys[2].Integrator_DSTATE = rtU.SOC0[2];
  }

  /* Saturate: '<S1>/Saturation' incorporates:
   *  DiscreteIntegrator: '<S3>/Integrator'
   */
  if (rtDW.CoreSubsys[2].Integrator_DSTATE > 1.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[2] = 1.0F;
  } else if (rtDW.CoreSubsys[2].Integrator_DSTATE < 0.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[2] = 0.0F;
  } else {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[2] = rtDW.CoreSubsys[2].Integrator_DSTATE;
  }

  /* Update for DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Current1'
   */
  rtDW.CoreSubsys[2].Integrator_IC_LOADING = 0U;
  rtDW.CoreSubsys[2].Integrator_DSTATE += 9.92063519E-7F * rtU.Current1;

  /* DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  ForEachSliceSelector generated from: '<S1>/SOC0'
   *  Inport: '<Root>/SOC0'
   */
  if (rtDW.CoreSubsys[3].Integrator_IC_LOADING != 0) {
    rtDW.CoreSubsys[3].Integrator_DSTATE = rtU.SOC0[3];
  }

  /* Saturate: '<S1>/Saturation' incorporates:
   *  DiscreteIntegrator: '<S3>/Integrator'
   */
  if (rtDW.CoreSubsys[3].Integrator_DSTATE > 1.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[3] = 1.0F;
  } else if (rtDW.CoreSubsys[3].Integrator_DSTATE < 0.0F) {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[3] = 0.0F;
  } else {
    /* Outport: '<Root>/y' incorporates:
     *  ForEachSliceAssignment generated from: '<S1>/y'
     */
    rtY.y[3] = rtDW.CoreSubsys[3].Integrator_DSTATE;
  }

  /* Update for DiscreteIntegrator: '<S3>/Integrator' incorporates:
   *  Gain: '<S1>/Gain'
   *  Inport: '<Root>/Current1'
   */
  rtDW.CoreSubsys[3].Integrator_IC_LOADING = 0U;
  rtDW.CoreSubsys[3].Integrator_DSTATE += 9.92063519E-7F * rtU.Current1;

  /* End of Outputs for SubSystem: '<Root>/SOC_CC' */
}

/* Model initialize function */
void SOC_CC_initialize(void)
{
  /* SystemInitialize for Iterator SubSystem: '<Root>/SOC_CC' */
  /* InitializeConditions for DiscreteIntegrator: '<S3>/Integrator' */
  rtDW.CoreSubsys[0].Integrator_IC_LOADING = 1U;
  rtDW.CoreSubsys[1].Integrator_IC_LOADING = 1U;
  rtDW.CoreSubsys[2].Integrator_IC_LOADING = 1U;
  rtDW.CoreSubsys[3].Integrator_IC_LOADING = 1U;

  /* End of SystemInitialize for SubSystem: '<Root>/SOC_CC' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
