/*
 * File: SOC_Hybride_cellul.h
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

#ifndef SOC_Hybride_cellul_h_
#define SOC_Hybride_cellul_h_
#ifndef SOC_Hybride_cellul_COMMON_INCLUDES_
#define SOC_Hybride_cellul_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* SOC_Hybride_cellul_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<S10>/Measurement function' */
typedef struct {
  uint32_T m_bpIndex[2];               /* '<S23>/OCV Table' */
} DW_CoreSubsys_f;

/* Block signals and states (default storage) for system '<S10>/State function' */
typedef struct {
  real32_T Probe[2];                   /* '<S25>/Probe' */
  uint32_T m_bpIndex[2];               /* '<S25>/R1' */
  uint32_T m_bpIndex_j[2];             /* '<S25>/C1' */
} DW_CoreSubsys_fw;

/* Block signals and states (default storage) for system '<Root>/SOC_Hybride_cellul' */
typedef struct {
  DW_CoreSubsys_fw CoreSubsys_p[7];    /* '<S10>/State function' */
  DW_CoreSubsys_f CoreSubsys[7];       /* '<S10>/Measurement function' */
  real32_T Assignment2[21];            /* '<S11>/Assignment2' */
  real32_T ImpAsg_InsertedFor_xk1_at_inpor[21];/* '<S20>/State function' */
  real32_T Delay_DSTATE_p[3];          /* '<S9>/Delay' */
  real32_T UnitDelayP_DSTATE[9];       /* '<S7>/Unit Delay - P' */
  real32_T Delay_DSTATE;               /* '<S1>/Delay' */
  real32_T last_valid_Current_state;   /* '<S5>/last_valid_Current_state' */
  real32_T last_valid_Current_state_n; /* '<S4>/last_valid_Current_state' */
  real32_T last_valid_Current_state_h; /* '<S6>/last_valid_Current_state' */
  real32_T Integrator_DSTATE;          /* '<S2>/Integrator' */
  real32_T last_valid_Current_state_n1;/* '<S12>/last_valid_Current_state' */
  real32_T last_valid_Current_state_a; /* '<S13>/last_valid_Current_state' */
  real32_T last_valid_Current_state_e; /* '<S14>/last_valid_Current_state' */
  int8_T If_ActiveSubsystem;           /* '<S1>/If' */
  uint8_T Integrator_IC_LOADING;       /* '<S2>/Integrator' */
  boolean_T icLoad;                    /* '<S1>/Delay' */
  boolean_T icLoad_p;                  /* '<S9>/Delay' */
} DW_CoreSubsys;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  DW_CoreSubsys CoreSubsys[1];         /* '<Root>/SOC_Hybride_cellul' */
} DW;

/* Invariant block signals for system '<S10>/State function' */
typedef struct {
  const real32_T Conversion;           /* '<S26>/Conversion' */
} ConstB_CoreSubsys_hb;

/* Invariant block signals for system '<Root>/SOC_Hybride_cellul' */
typedef struct {
  const real32_T Conversion;           /* '<S16>/Conversion' */
  ConstB_CoreSubsys_hb CoreSubsys_p;   /* '<S10>/State function' */
} ConstB_CoreSubsys;

/* Invariant block signals (default storage) */
typedef struct {
  ConstB_CoreSubsys CoreSubsys;        /* '<Root>/SOC_Hybride_cellul' */
} ConstB;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: Q
   * Referenced by: '<S10>/MATLAB Function'
   */
  real_T MATLABFunction_Q[9];

  /* Pooled Parameter (Expression: Wc)
   * Referenced by:
   *   '<S10>/MATLAB Function'
   *   '<S10>/updatePy'
   */
  real_T pooled1[7];

  /* Pooled Parameter (Expression: single(Wm))
   * Referenced by:
   *   '<S19>/Constant'
   *   '<S20>/Constant'
   */
  real32_T pooled9[7];

  /* Expression: single(ModuleType1.V0_matCell)
   * Referenced by: '<S23>/OCV Table'
   */
  real32_T OCVTable_tableData[33];

  /* Pooled Parameter (Expression: single(ModuleType1.SOC_vecCell))
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  real32_T pooled10[11];

  /* Pooled Parameter (Expression: single(ModuleType1.T_vecCell))
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  real32_T pooled11[3];

  /* Expression: single(ModuleType1.R1_matCell)
   * Referenced by: '<S25>/R1'
   */
  real32_T R1_tableData[33];

  /* Expression: single(C1_mat)
   * Referenced by: '<S25>/C1'
   */
  real32_T C1_tableData[33];

  /* Expression: single(diag(Wc))
   * Referenced by: '<S10>/Constant'
   */
  real32_T Constant_Value_f[49];

  /* Computed Parameter: UnitDelayP_InitialCondition
   * Referenced by: '<S7>/Unit Delay - P'
   */
  real32_T UnitDelayP_InitialCondition[9];

  /* Pooled Parameter (Expression: )
   * Referenced by:
   *   '<S23>/OCV Table'
   *   '<S25>/C1'
   *   '<S25>/R1'
   */
  uint32_T pooled14[2];
} ConstP;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real32_T Current;                    /* '<Root>/Current' */
  real32_T CellVoltage;                /* '<Root>/CellVoltage' */
  real32_T CellTemperature;            /* '<Root>/CellTemperature' */
  real32_T InitialR0;                  /* '<Root>/InitialR0' */
  real32_T SOC0;                       /* '<Root>/SOC0' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T SOC;                        /* '<Root>/SOC' */
  real_T ccukf;                        /* '<Root>/cc//ukf' */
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
extern void SOC_Hybride_cellul_initialize(void);
extern void SOC_Hybride_cellul_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S2>/Constant1' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Data Type Duplicate' : Unused code path elimination
 * Block '<S22>/Data Type Duplicate' : Unused code path elimination
 * Block '<S24>/Data Type Duplicate' : Unused code path elimination
 * Block '<S26>/Data Type Duplicate' : Unused code path elimination
 * Block '<S27>/Data Type Duplicate' : Unused code path elimination
 * Block '<S28>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Conversion' : Eliminate redundant data type conversion
 * Block '<S22>/Conversion' : Eliminate redundant data type conversion
 * Block '<S24>/Conversion' : Eliminate redundant data type conversion
 * Block '<S11>/Data Type Conversion1' : Eliminate redundant data type conversion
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
 * hilite_system('BMS/SOC_Hybride_cellul')    - opens subsystem BMS/SOC_Hybride_cellul
 * hilite_system('BMS/SOC_Hybride_cellul/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'BMS'
 * '<S1>'   : 'BMS/SOC_Hybride_cellul'
 * '<S2>'   : 'BMS/SOC_Hybride_cellul/If Action Subsystem1'
 * '<S3>'   : 'BMS/SOC_Hybride_cellul/If Action Subsystem2'
 * '<S4>'   : 'BMS/SOC_Hybride_cellul/Subsystem1'
 * '<S5>'   : 'BMS/SOC_Hybride_cellul/Subsystem3'
 * '<S6>'   : 'BMS/SOC_Hybride_cellul/Subsystem4'
 * '<S7>'   : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF'
 * '<S8>'   : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Correction'
 * '<S9>'   : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Delay - X'
 * '<S10>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction'
 * '<S11>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Sigma points'
 * '<S12>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Subsystem'
 * '<S13>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Subsystem2'
 * '<S14>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Subsystem3'
 * '<S15>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Correction/updatePk'
 * '<S16>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Delay - X/Data Type Conversion Inherited'
 * '<S17>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/Data Type Conversion Inherited'
 * '<S18>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/MATLAB Function'
 * '<S19>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/Measurement function'
 * '<S20>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/State function'
 * '<S21>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/updatePy'
 * '<S22>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/Measurement function/Data Type Conversion Inherited'
 * '<S23>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/Measurement function/Measurement function'
 * '<S24>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/State function/Data Type Conversion Inherited'
 * '<S25>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/State function/State function'
 * '<S26>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Prediction/State function/State function/Data Type Conversion Inherited'
 * '<S27>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Sigma points/Data Type Conversion Inherited'
 * '<S28>'  : 'BMS/SOC_Hybride_cellul/If Action Subsystem2/UKF/Sigma points/Data Type Conversion Inherited1'
 */
#endif                                 /* SOC_Hybride_cellul_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
