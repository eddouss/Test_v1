/*
 * File: Calibration.h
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

#ifndef Calibration_h_
#define Calibration_h_
#include <stdbool.h>
#include <stdint.h>
#include "complex_types.h"
#include "SOC_Estimator_types.h"

/* Exported data define */

/* Definition for custom storage class: Define */
#define CurrentInvalide                200.0F                    /* Referenced by: '<S3>/Constant1' */
#define Delta_Min_Max                  0.05F                     /* Referenced by: '<S30>/Constant1' */
#define HighKnee                       3.4F                      /* Referenced by: '<S3>/Constant2' */
#define LowKnee                        2.9F                      /* Referenced by: '<S3>/Constant' */
#define SwitchOffSoc                   0.0F                      /* Referenced by:
                                                                  * '<S1>/Constant9'
                                                                  * '<S9>/Saturation'
                                                                  */
#define SwitchOnSoc                    1.0F                      /* Referenced by:
                                                                  * '<S1>/Constant7'
                                                                  * '<S9>/Saturation'
                                                                  */
#define VoltageInvalide                5.0F                      /* Referenced by: '<S3>/Constant4' */
#endif                                 /* Calibration_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
