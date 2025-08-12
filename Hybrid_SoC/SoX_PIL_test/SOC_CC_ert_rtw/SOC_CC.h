/*
 * File: SOC_CC.h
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

#ifndef SOC_CC_h_
#define SOC_CC_h_
#ifndef SOC_CC_COMMON_INCLUDES_
#define SOC_CC_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* SOC_CC_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Block signals and states (default storage) for system '<Root>/SOC_CC' */
typedef struct {
  real32_T Integrator_DSTATE;          /* '<S3>/Integrator' */
  uint8_T Integrator_IC_LOADING;       /* '<S3>/Integrator' */
} DW_CoreSubsys;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  DW_CoreSubsys CoreSubsys[4];         /* '<Root>/SOC_CC' */
} DW;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real32_T Current1;                   /* '<Root>/Current1' */
  real32_T SOC0[4];                    /* '<Root>/SOC0' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T y[4];                       /* '<Root>/y' */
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

/* Model entry point functions */
extern void SOC_CC_initialize(void);
extern void SOC_CC_step(void);

/* Real-time Model object */
extern RT_MODEL *const rtM;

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
 * hilite_system('BMS/SOC_CC')    - opens subsystem BMS/SOC_CC
 * hilite_system('BMS/SOC_CC/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'BMS'
 * '<S1>'   : 'BMS/SOC_CC'
 * '<S2>'   : 'BMS/SOC_CC/Integrator'
 * '<S3>'   : 'BMS/SOC_CC/Integrator/Discrete'
 */
#endif                                 /* SOC_CC_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
