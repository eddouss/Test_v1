/*
 * File: SOC_Estimator_types.h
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

#ifndef SOC_Estimator_types_h_
#define SOC_Estimator_types_h_

/* Includes for objects with custom storage classes */
#include "CalibNum.h"

/*
 * Constraints for division operations in dimension variants
 */
#if (1 == 0) || ((NumberOfCells % 1) != 0)
# error "The preprocessor definition '1' must not be equal to zero and     the division of 'NumberOfCells' by '1' must not have a remainder."
#endif

/*
 * Registered constraints for dimension variants
 */
/* Constraint 'NumberOfCells == 416' registered by:
 * '<S1>/Reshape'
 */
#if NumberOfCells != 416
# error "The preprocessor definition 'NumberOfCells' must be equal to '416'"
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_SOC_Estimator_T RT_MODEL_SOC_Estimator_T;

#endif                                 /* SOC_Estimator_types_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
