/*
 * File: SOC_Estimator.h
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

#ifndef SOC_Estimator_h_
#define SOC_Estimator_h_
#ifndef SOC_Estimator_COMMON_INCLUDES_
#define SOC_Estimator_COMMON_INCLUDES_
#include <stdbool.h>
#include <stdint.h>
#include "complex_types.h"
#define __TMWTYPES__                                             /* Inferred types compatibility mode */
#include "MeanMaxMin.h"
#endif                                 /* SOC_Estimator_COMMON_INCLUDES_ */

#include "SOC_Estimator_types.h"
#include "CalibNum.h"

/* Includes for objects with custom storage classes */
#include "Calibration.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals for system '<S11>/State function' */
typedef struct {
  float Probe[2];                      /* '<S26>/Probe' */
} B_CoreSubsys_SOC_Estimator_c_T;

/* Block states (default storage) for system '<S11>/State function' */
typedef struct {
  uint32_t m_bpIndex[2];               /* '<S26>/R1' */
  uint32_t m_bpIndex_e[2];             /* '<S26>/C1' */
} DW_CoreSubsys_SOC_Estimator_f_T;

/* Block states (default storage) for system '<S11>/Measurement function' */
typedef struct {
  uint32_t m_bpIndex[2];               /* '<S24>/OCV Table' */
} DW_CoreSubsys_SOC_Estimato_fw_T;

/* Block signals for system '<S1>/Subsystem' */
typedef struct {
  float Assignment2[21];               /* '<S12>/Assignment2' */
  float ImpAsg_InsertedFor_xk1_at_inpor[21];/* '<S18>/State function' */
  B_CoreSubsys_SOC_Estimator_c_T CoreSubsys[7];/* '<S11>/State function' */
} B_CoreSubsys_SOC_Estimator_T;

/* Block states (default storage) for system '<S1>/Subsystem' */
typedef struct {
  float Delay_DSTATE[3];               /* '<S10>/Delay' */
  float UnitDelayP1_DSTATE[9];         /* '<S8>/Unit Delay - P1' */
  float UnitDelay_DSTATE;              /* '<S3>/Unit Delay' */
  bool icLoad;                         /* '<S10>/Delay' */
  DW_CoreSubsys_SOC_Estimato_fw_T CoreSubsys_p[7];/* '<S11>/Measurement function' */
  DW_CoreSubsys_SOC_Estimator_f_T CoreSubsys[7];/* '<S11>/State function' */
} DW_CoreSubsys_SOC_Estimator_T;

/* Block signals (default storage) */
typedef struct {
  int32_t ImpAsg_InsertedFor_ForEachc[NumberOfCells];/* '<S3>/For Each' */
  float b[49];
  float a__1[27];
  float residual[27];
  float b_A[27];
  float residual_m[21];
  float ImpAsg_InsertedFor_Wm_ixk1_[21];/* '<S18>/Product' */
  float MathFunction[9];               /* '<S11>/Math Function' */
  float Gain_l[9];                     /* '<S12>/Gain' */
  float Y1[7];                         /* '<S11>/updatePy2' */
  float ImpAsg_InsertedFor_y_at_inp[7];/* '<S17>/Measurement function' */
  float ImpAsg_InsertedFor_Wm_iy_i_[7];/* '<S17>/Product' */
  float fv[4];
  float b_c[3];
  float s[3];
  float x[3];
  float Kk1_h[3];                      /* '<S9>/Product1' */
  float SumofElements[3];              /* '<S11>/Sum of Elements' */
  float S_funcMeanMaxMin[3];           /* '<S1>/S_funcMeanMaxMin' */
  float tau[3];
  float work[3];
  float t;
  float absxk;
  float Switch;                        /* '<S6>/Switch' */
  float ImpSel_InsertedFor_CellTemp;
  float uDLookupTable;                 /* '<S1>/1-D Lookup Table' */
  float Add_l;                         /* '<S1>/Add' */
  float Switch_j;                      /* '<S1>/Switch' */
  float b_c_c;
  float rtb_TmpSignalConversionAtDela_k;
  int32_t d_k;
  int32_t iAcol;
  int32_t ForEach_itr;
  int32_t ForEach_itr_o;
  int32_t ForEach_itr_f;
  int32_t i;
  int32_t rtb_MathFunction_tmp;
  int32_t d_i;
  int32_t ii;
  B_CoreSubsys_SOC_Estimator_T CoreSubsys[NumberOfCells];/* '<S1>/Subsystem' */
} B_SOC_Estimator_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  double UnitDelay6_DSTATE;            /* '<S7>/Unit Delay6' */
  double UnitDelay7_DSTATE;            /* '<S7>/Unit Delay7' */
  double UnitDelay8_DSTATE;            /* '<S7>/Unit Delay8' */
  float UnitDelay2_DSTATE[NumberOfCells];/* '<S1>/Unit Delay2' */
  float UnitDelay1_DSTATE;             /* '<S5>/Unit Delay1' */
  float UnitDelay6_DSTATE_j;           /* '<S1>/Unit Delay6' */
  float UnitDelay3_DSTATE[NumberOfCells];/* '<S1>/Unit Delay3' */
  float UnitDelay2_DSTATE_f;           /* '<S7>/Unit Delay2' */
  float UnitDelay3_DSTATE_c;           /* '<S7>/Unit Delay3' */
  float UnitDelay9_DSTATE;             /* '<S7>/Unit Delay9' */
  float UnitDelay4_DSTATE_k;           /* '<S1>/Unit Delay4' */
  float UnitDelay1_DSTATE_e;           /* '<S1>/Unit Delay1' */
  bool UnitDelay1_DSTATE_a;            /* '<S6>/Unit Delay1' */
  DW_CoreSubsys_SOC_Estimator_T CoreSubsys[NumberOfCells];/* '<S1>/Subsystem' */
} DW_SOC_Estimator_T;

/* Invariant block signals for system '<S1>/Subsystem' */
typedef struct {
  const float Switch1;                 /* '<S19>/Switch1' */
  const float Switch1_f[9];            /* '<S20>/Switch1' */
} ConstB_CoreSubsys_SOC_Estimat_T;

/* Invariant block signals (default storage) */
typedef struct {
  ConstB_CoreSubsys_SOC_Estimat_T CoreSubsys;/* '<S1>/Subsystem' */
} ConstB_SOC_Estimator_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Pooled Parameter (Expression: single(Wm))
   * Referenced by:
   *   '<S17>/Constant'
   *   '<S18>/Constant'
   */
  float pooled3[7];

  /* Expression: single(C1_mat)
   * Referenced by: '<S26>/Constant'
   */
  float Constant_Value[33];

  /* Expression: single(ModuleType1.R1_matCell)
   * Referenced by: '<S26>/R1'
   */
  float R1_tableData[33];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  float pooled5[11];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  float pooled6[3];

  /* Expression: single(ModuleType1.V0_matCell)
   * Referenced by: '<S24>/OCV Table'
   */
  float OCVTable_tableData[33];

  /* Expression: single(diag(Wc))
   * Referenced by: '<S11>/Constant'
   */
  float Constant_Value_k[49];

  /* Pooled Parameter (Expression: single(Wc))
   * Referenced by:
   *   '<S19>/Constant'
   *   '<S20>/Constant'
   */
  float pooled8[7];

  /* Computed Parameter: UnitDelayP1_InitialCondition
   * Referenced by: '<S8>/Unit Delay - P1'
   */
  float UnitDelayP1_InitialCondition[9];

  /* Expression: single([1 0.95 0.90 0.80 0.70 0.60 0.50])
   * Referenced by: '<S1>/1-D Lookup Table'
   */
  float uDLookupTable_tableData[7];

  /* Computed Parameter: uDLookupTable_bp01Data
   * Referenced by: '<S1>/1-D Lookup Table'
   */
  float uDLookupTable_bp01Data[7];

  /* Pooled Parameter (Mixed Expressions)
   * Referenced by:
   *   '<S24>/OCV Table'
   *   '<S26>/C1'
   *   '<S26>/R1'
   */
  uint32_t pooled10[2];
} ConstP_SOC_Estimator_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  int32_t Current;                     /* '<Root>/Current' */
  int32_t CellVoltage[NumberOfCells];  /* '<Root>/CellVoltage' */
  float CellTemperature[NumberOfCells];/* '<Root>/CellTemperature' */
  float SoCColomb;                     /* '<Root>/SoCColomb' */
  float R00[NumberOfCells];            /* '<Root>/R00' */
  float SOC0[NumberOfCells];           /* '<Root>/SOC0' */
  bool FullCharge;                     /* '<Root>/FullCharge' */
  float Duration;                      /* '<Root>/Duration' */
  bool CFG_Use_SocColomb;              /* '<Root>/CFG_Use_SocColomb' */
} ExtU_SOC_Estimator_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  bool Kalman_enabled[NumberOfCells];  /* '<Root>/Kalman_enabled' */
  float SOC_KALMAN[NumberOfCells];     /* '<Root>/SOC_KALMAN' */
  float R0[NumberOfCells];             /* '<Root>/R0' */
  float SOC_KALMAN_Min;                /* '<Root>/SOC_KALMAN_Min' */
  float SOC_KALMAN_Max;                /* '<Root>/SOC_KALMAN_Max' */
  bool High_Delta_MinMax;              /* '<Root>/High_Delta_MinMax' */
  float SOC_KALMAN_Mean;               /* '<Root>/SOC_KALMAN_Mean' */
  bool IsLastIterDone;                 /* '<Root>/IsLastIterDone' */
  float NumberOfcycle;                 /* '<Root>/NumberOfcycle' */
} ExtY_SOC_Estimator_T;

/* Real-time Model Data Structure */
struct tag_RTM_SOC_Estimator_T {
  const char * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_SOC_Estimator_T SOC_Estimator_B;

/* Block states (default storage) */
extern DW_SOC_Estimator_T SOC_Estimator_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_SOC_Estimator_T SOC_Estimator_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_SOC_Estimator_T SOC_Estimator_Y;
extern const ConstB_SOC_Estimator_T SOC_Estimator_ConstB;/* constant block i/o */

/* Constant parameters (default storage) */
extern const ConstP_SOC_Estimator_T SOC_Estimator_ConstP;

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern int16_t EndCondit;              /* Variable: EndCondit
                                        * Referenced by: '<S1>/Constant4'
                                        */
extern int16_t StartCondit;            /* Variable: StartCondit
                                        * Referenced by: '<S1>/Constant3'
                                        */

/* Model entry point functions */
extern void SOC_Estimator_initialize(void);
extern void SOC_Estimator_step(void);
extern void SOC_Estimator_terminate(void);

/* Real-time Model object */
extern RT_MODEL_SOC_Estimator_T *const SOC_Estimator_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S15>/Data Type Duplicate' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<S23>/Data Type Duplicate' : Unused code path elimination
 * Block '<S25>/Data Type Duplicate' : Unused code path elimination
 * Block '<S27>/Data Type Duplicate' : Unused code path elimination
 * Block '<S28>/Data Type Duplicate' : Unused code path elimination
 * Block '<S29>/Data Type Duplicate' : Unused code path elimination
 * Block '<S15>/Conversion' : Eliminate redundant data type conversion
 * Block '<S16>/Conversion' : Eliminate redundant data type conversion
 * Block '<S23>/Conversion' : Eliminate redundant data type conversion
 * Block '<S25>/Conversion' : Eliminate redundant data type conversion
 * Block '<S27>/Conversion' : Eliminate redundant data type conversion
 * Block '<S26>/Data Type Conversion7' : Eliminate redundant data type conversion
 * Block '<S8>/Rate Transition' : Eliminated since input and output rates are identical
 * Block '<S8>/Rate Transition1' : Eliminated since input and output rates are identical
 * Block '<S8>/Rate Transition2' : Eliminated since input and output rates are identical
 * Block '<S8>/Rate Transition3' : Eliminated since input and output rates are identical
 * Block '<S8>/Rate Transition4' : Eliminated since input and output rates are identical
 * Block '<S28>/Conversion' : Eliminate redundant data type conversion
 * Block '<S29>/Conversion' : Eliminate redundant data type conversion
 * Block '<S5>/Data Type Conversion' : Eliminate redundant data type conversion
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
 * hilite_system('SOC_ESTIMATION/SOC_Estimator')    - opens subsystem SOC_ESTIMATION/SOC_Estimator
 * hilite_system('SOC_ESTIMATION/SOC_Estimator/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'SOC_ESTIMATION'
 * '<S1>'   : 'SOC_ESTIMATION/SOC_Estimator'
 * '<S2>'   : 'SOC_ESTIMATION/SOC_Estimator/MATLAB Function'
 * '<S3>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem'
 * '<S4>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem2'
 * '<S5>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem3'
 * '<S6>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem5'
 * '<S7>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem6'
 * '<S8>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF'
 * '<S9>'   : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Correction'
 * '<S10>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Delay - X'
 * '<S11>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction'
 * '<S12>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Sigma points'
 * '<S13>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Subsystem'
 * '<S14>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Correction/updatePk1'
 * '<S15>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Delay - X/Data Type Conversion Inherited'
 * '<S16>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Data Type Conversion Inherited'
 * '<S17>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Measurement function'
 * '<S18>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/State function'
 * '<S19>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Subsystem1'
 * '<S20>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Subsystem2'
 * '<S21>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/updateP2'
 * '<S22>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/updatePy2'
 * '<S23>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Measurement function/Data Type Conversion Inherited'
 * '<S24>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/Measurement function/Measurement function'
 * '<S25>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/State function/Data Type Conversion Inherited'
 * '<S26>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/State function/State function'
 * '<S27>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Prediction/State function/State function/Data Type Conversion Inherited'
 * '<S28>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Sigma points/Data Type Conversion Inherited'
 * '<S29>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem/UKF/Sigma points/Data Type Conversion Inherited1'
 * '<S30>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem6/Subsystem'
 * '<S31>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem6/Subsystem1'
 * '<S32>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem6/Subsystem2'
 * '<S33>'  : 'SOC_ESTIMATION/SOC_Estimator/Subsystem6/Subsystem5'
 */
#endif                                 /* SOC_Estimator_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
