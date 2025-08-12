/*
 * File: UKF_SOC_416.h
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

#ifndef UKF_SOC_416_h_
#define UKF_SOC_416_h_
#ifndef UKF_SOC_416_COMMON_INCLUDES_
#define UKF_SOC_416_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* UKF_SOC_416_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<S6>/Measurement function' */
typedef struct {
  uint32_T m_bpIndex[2];               /* '<S19>/OCV Table' */
} DW_CoreSubsys_f;

/* Block signals and states (default storage) for system '<S6>/State function' */
typedef struct {
  real32_T Probe[2];                   /* '<S21>/Probe' */
  uint32_T m_bpIndex[2];               /* '<S21>/R1' */
  uint32_T m_bpIndex_o[2];             /* '<S21>/C1' */
} DW_CoreSubsys_fw;

/* Block signals and states (default storage) for system '<Root>/UKF_SOC_416' */
typedef struct {
  DW_CoreSubsys_fw CoreSubsys_p[7];    /* '<S6>/State function' */
  DW_CoreSubsys_f CoreSubsys[7];       /* '<S6>/Measurement function' */
  real32_T Assignment2[21];            /* '<S7>/Assignment2' */
  real32_T ImpAsg_InsertedFor_xk1_at_inpor[21];/* '<S16>/State function' */
  real32_T Delay_DSTATE[3];            /* '<S5>/Delay' */
  real32_T UnitDelayP_DSTATE[9];       /* '<S3>/Unit Delay - P' */
  real32_T last_valid_Current_state;   /* '<S8>/last_valid_Current_state' */
  real32_T last_valid_Current_state_b; /* '<S10>/last_valid_Current_state' */
  real32_T last_valid_Current_state_c; /* '<S9>/last_valid_Current_state' */
  boolean_T icLoad;                    /* '<S5>/Delay' */
} DW_CoreSubsys;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  DW_CoreSubsys CoreSubsys[416];       /* '<Root>/UKF_SOC_416' */
} DW;

/* Invariant block signals for system '<S6>/State function' */
typedef struct {
  const real32_T Conversion;           /* '<S22>/Conversion' */
} ConstB_CoreSubsys_hb;

/* Invariant block signals for system '<Root>/UKF_SOC_416' */
typedef struct {
  const real32_T Conversion;           /* '<S12>/Conversion' */
  ConstB_CoreSubsys_hb CoreSubsys_p;   /* '<S6>/State function' */
} ConstB_CoreSubsys;

/* Invariant block signals (default storage) */
typedef struct {
  ConstB_CoreSubsys CoreSubsys;        /* '<Root>/UKF_SOC_416' */
} ConstB;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: Q
   * Referenced by: '<S6>/MATLAB Function'
   */
  real_T MATLABFunction_Q[9];

  /* Pooled Parameter (Expression: Wc)
   * Referenced by:
   *   '<S6>/MATLAB Function'
   *   '<S6>/updatePy'
   */
  real_T pooled1[7];

  /* Pooled Parameter (Expression: single(Wm))
   * Referenced by:
   *   '<S15>/Constant'
   *   '<S16>/Constant'
   */
  real32_T pooled3[7];

  /* Expression: single(ModuleType1.V0_matCell)
   * Referenced by: '<S19>/OCV Table'
   */
  real32_T OCVTable_tableData[33];

  /* Pooled Parameter (Expression: single(ModuleType1.SOC_vecCell))
   * Referenced by:
   *   '<S19>/OCV Table'
   *   '<S21>/C1'
   *   '<S21>/R1'
   */
  real32_T pooled4[11];

  /* Pooled Parameter (Expression: single(ModuleType1.T_vecCell))
   * Referenced by:
   *   '<S19>/OCV Table'
   *   '<S21>/C1'
   *   '<S21>/R1'
   */
  real32_T pooled5[3];

  /* Expression: single(ModuleType1.R1_matCell)
   * Referenced by: '<S21>/R1'
   */
  real32_T R1_tableData[33];

  /* Expression: single(C1_mat)
   * Referenced by: '<S21>/C1'
   */
  real32_T C1_tableData[33];

  /* Expression: single(diag(Wc))
   * Referenced by: '<S6>/Constant'
   */
  real32_T Constant_Value_k[49];

  /* Computed Parameter: UnitDelayP_InitialCondition
   * Referenced by: '<S3>/Unit Delay - P'
   */
  real32_T UnitDelayP_InitialCondition[9];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S19>/OCV Table'
   *   '<S21>/C1'
   *   '<S21>/R1'
   */
  uint32_T pooled8[2];
} ConstP;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real32_T Current;                    /* '<Root>/Current' */
  real32_T CellVoltage[416];           /* '<Root>/CellVoltage' */
  real32_T CellTemperature[416];       /* '<Root>/CellTemperature' */
  real32_T InitialR0[416];             /* '<Root>/R00' */
  real32_T SOC0[416];                  /* '<Root>/SOC0' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T SOC[416];                   /* '<Root>/SOC' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;
extern const ConstB rtConstB;          /* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP rtConstP;

/* Model entry point functions */
extern void UKF_SOC_416_initialize(void);
extern void UKF_SOC_416_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S12>/Data Type Duplicate' : Unused code path elimination
 * Block '<S13>/Data Type Duplicate' : Unused code path elimination
 * Block '<S18>/Data Type Duplicate' : Unused code path elimination
 * Block '<S20>/Data Type Duplicate' : Unused code path elimination
 * Block '<S22>/Data Type Duplicate' : Unused code path elimination
 * Block '<S23>/Data Type Duplicate' : Unused code path elimination
 * Block '<S24>/Data Type Duplicate' : Unused code path elimination
 * Block '<S13>/Conversion' : Eliminate redundant data type conversion
 * Block '<S18>/Conversion' : Eliminate redundant data type conversion
 * Block '<S20>/Conversion' : Eliminate redundant data type conversion
 * Block '<S3>/Rate Transition' : Eliminated since input and output rates are identical
 * Block '<S3>/Rate Transition1' : Eliminated since input and output rates are identical
 * Block '<S3>/Rate Transition2' : Eliminated since input and output rates are identical
 * Block '<S3>/Rate Transition3' : Eliminated since input and output rates are identical
 * Block '<S3>/Rate Transition4' : Eliminated since input and output rates are identical
 * Block '<S3>/Reshape' : Reshape block reduction
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Note that this particular code originates from a subsystem build,
 * and has its own system numbers different from the parent model.
 * Refer to the system hierarchy for this subsystem below, and use the
 * MATLAB hilite_system command to trace the generated code back
 * to the parent model.  For example,
 *
 * hilite_system('BMS/UKF_SOC_416')    - opens subsystem BMS/UKF_SOC_416
 * hilite_system('BMS/UKF_SOC_416/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'BMS'
 * '<S1>'   : 'BMS/UKF_SOC_416'
 * '<S2>'   : 'BMS/UKF_SOC_416/SOC_Estimator'
 * '<S3>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF'
 * '<S4>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Correction'
 * '<S5>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Delay - X'
 * '<S6>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction'
 * '<S7>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Sigma points'
 * '<S8>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Subsystem'
 * '<S9>'   : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Subsystem1'
 * '<S10>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Subsystem2'
 * '<S11>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Correction/updatePk'
 * '<S12>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Delay - X/Data Type Conversion Inherited'
 * '<S13>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/Data Type Conversion Inherited'
 * '<S14>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/MATLAB Function'
 * '<S15>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/Measurement function'
 * '<S16>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/State function'
 * '<S17>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/updatePy'
 * '<S18>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/Measurement function/Data Type Conversion Inherited'
 * '<S19>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/Measurement function/Measurement function'
 * '<S20>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/State function/Data Type Conversion Inherited'
 * '<S21>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/State function/State function'
 * '<S22>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Prediction/State function/State function/Data Type Conversion Inherited'
 * '<S23>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Sigma points/Data Type Conversion Inherited'
 * '<S24>'  : 'BMS/UKF_SOC_416/SOC_Estimator/UKF/Sigma points/Data Type Conversion Inherited1'
 */
#endif                                 /* UKF_SOC_416_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
