/*
 * File: RUL_Algo.h
 *
 * Code generated for Simulink model 'RUL_Algo'.
 *
 * Model version                  : 1.0
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Tue Aug 12 03:58:33 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Texas Instruments->TMS570 Cortex-R4
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef RUL_Algo_h_
#define RUL_Algo_h_
#ifndef RUL_Algo_COMMON_INCLUDES_
#define RUL_Algo_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "math.h"
#endif                                 /* RUL_Algo_COMMON_INCLUDES_ */

#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM RT_MODEL;

/* Custom Type definition for MATLAB Function: '<S1>/RUL_Algo' */
#ifndef struct_tag_eeH2coMpY11iMBb4AcCW2C
#define struct_tag_eeH2coMpY11iMBb4AcCW2C

struct tag_eeH2coMpY11iMBb4AcCW2C
{
  int32_T IteratorPosition;
};

#endif                                 /* struct_tag_eeH2coMpY11iMBb4AcCW2C */

#ifndef typedef_c_controllib_internal_blocks_rl
#define typedef_c_controllib_internal_blocks_rl

typedef struct tag_eeH2coMpY11iMBb4AcCW2C c_controllib_internal_blocks_rl;

#endif                             /* typedef_c_controllib_internal_blocks_rl */

#ifndef struct_tag_s9upLbMZBR7BoSoXJ2kLt
#define struct_tag_s9upLbMZBR7BoSoXJ2kLt

struct tag_s9upLbMZBR7BoSoXJ2kLt
{
  c_controllib_internal_blocks_rl DataIterator;
};

#endif                                 /* struct_tag_s9upLbMZBR7BoSoXJ2kLt */

#ifndef typedef_d_controllib_internal_blocks_rl
#define typedef_d_controllib_internal_blocks_rl

typedef struct tag_s9upLbMZBR7BoSoXJ2kLt d_controllib_internal_blocks_rl;

#endif                             /* typedef_d_controllib_internal_blocks_rl */

#ifndef struct_tag_BlgwLpgj2bjudmbmVKWwDE
#define struct_tag_BlgwLpgj2bjudmbmVKWwDE

struct tag_BlgwLpgj2bjudmbmVKWwDE
{
  uint32_T f1[8];
};

#endif                                 /* struct_tag_BlgwLpgj2bjudmbmVKWwDE */

#ifndef typedef_cell_wrap
#define typedef_cell_wrap

typedef struct tag_BlgwLpgj2bjudmbmVKWwDE cell_wrap;

#endif                                 /* typedef_cell_wrap */

/* Custom Type definition for MATLAB Function: '<S1>/RUL_Algo' */
#ifndef struct_tag_hgB9eDKPl32jn50d9nOO1C
#define struct_tag_hgB9eDKPl32jn50d9nOO1C

struct tag_hgB9eDKPl32jn50d9nOO1C
{
  uint32_T f1[8];
};

#endif                                 /* struct_tag_hgB9eDKPl32jn50d9nOO1C */

#ifndef typedef_cell_wrap_3
#define typedef_cell_wrap_3

typedef struct tag_hgB9eDKPl32jn50d9nOO1C cell_wrap_3;

#endif                                 /* typedef_cell_wrap_3 */

#ifndef struct_tag_rxrogXieIXKUozwnyBM2AG
#define struct_tag_rxrogXieIXKUozwnyBM2AG

struct tag_rxrogXieIXKUozwnyBM2AG
{
  int32_T isInitialized;
  cell_wrap_3 inputVarSize[2];
  real32_T ForgettingFactor_;
  real32_T InitialParameters_[3];
  real32_T InitialParameterCovariance_[9];
  d_controllib_internal_blocks_rl *Estimator_;
  boolean_T EnableAdaptation;
  real32_T Parameters_[3];
  real32_T ParameterCovariance_[9];
  d_controllib_internal_blocks_rl _pobj0;
};

#endif                                 /* struct_tag_rxrogXieIXKUozwnyBM2AG */

#ifndef typedef_recursiveLS
#define typedef_recursiveLS

typedef struct tag_rxrogXieIXKUozwnyBM2AG recursiveLS;

#endif                                 /* typedef_recursiveLS */

#ifndef struct_tag_Mm4dXPfAfkNjQ6osDUJlvC
#define struct_tag_Mm4dXPfAfkNjQ6osDUJlvC

struct tag_Mm4dXPfAfkNjQ6osDUJlvC
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  boolean_T TunablePropsChanged;
  cell_wrap inputVarSize;
  int32_T NumChannels;
  int32_T FrameLength;
  real32_T pCumSum;
  real32_T pCumSumRev[9];
  real32_T pCumRevIndex;
  real32_T pModValueRev;
};

#endif                                 /* struct_tag_Mm4dXPfAfkNjQ6osDUJlvC */

#ifndef typedef_dsp_simulink_MovingAverage
#define typedef_dsp_simulink_MovingAverage

typedef struct tag_Mm4dXPfAfkNjQ6osDUJlvC dsp_simulink_MovingAverage;

#endif                                 /* typedef_dsp_simulink_MovingAverage */

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  recursiveLS rls_estimator;           /* '<S1>/RUL_Algo' */
  dsp_simulink_MovingAverage obj;      /* '<S5>/Moving Average' */
  real32_T Add;                        /* '<S10>/Add' */
  real32_T MovingAverage;              /* '<S5>/Moving Average' */
  real32_T Delay_DSTATE;               /* '<S9>/Delay' */
  real32_T UnitDelay2_DSTATE;          /* '<S2>/Unit Delay2' */
  real32_T UnitDelay_DSTATE;           /* '<S2>/Unit Delay' */
  uint32_T UnitDelay_DSTATE_b;         /* '<S8>/Unit Delay' */
  uint32_T UnitDelay1_DSTATE;          /* '<S2>/Unit Delay1' */
  boolean_T rls_estimator_not_empty;   /* '<S1>/RUL_Algo' */
} DW;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState _Trig_ZCE;                /* '<S9>/ ' */
} PrevZCX;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real32_T Degradation_meas;           /* '<Root>/Degradation_meas' */
  real32_T Cycle_meas;                 /* '<Root>/Cycle_meas' */
  real32_T DEGRADATION_EOL_IN;         /* '<Root>/DEGRADATION_EOL_IN' */
  real32_T FORGETTING_FACTOR_IN;       /* '<Root>/FORGETTING_FACTOR_IN' */
  real32_T INIT_RUL;                   /* '<Root>/INIT_RUL' */
  real32_T Simple_Time;                /* '<Root>/Simple_Time' */
} ExtU;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T RUL_predicted;              /* '<Root>/RUL_predicted' */
  real32_T RUL_Time;                   /* '<Root>/RUL_Time' */
} ExtY;

/* Real-time Model Data Structure */
struct tag_RTM {
  const char_T * volatile errorStatus;
};

/* Block signals and states (default storage) */
extern DW rtDW;

/* Zero-crossing (trigger) state */
extern PrevZCX rtPrevZCX;

/* External inputs (root inport signals with default storage) */
extern ExtU rtU;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY rtY;

/* Model entry point functions */
extern void RUL_Algo_initialize(void);
extern void RUL_Algo_step(void);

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
 * hilite_system('RUL_Model/RUL_Algo')    - opens subsystem RUL_Model/RUL_Algo
 * hilite_system('RUL_Model/RUL_Algo/Kp') - opens and selects block Kp
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'RUL_Model'
 * '<S1>'   : 'RUL_Model/RUL_Algo'
 * '<S2>'   : 'RUL_Model/RUL_Algo/Dynamic_RUL_Time'
 * '<S3>'   : 'RUL_Model/RUL_Algo/RUL_Algo'
 * '<S4>'   : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole'
 * '<S5>'   : 'RUL_Model/RUL_Algo/Dynamic_RUL_Time/Subsystem'
 * '<S6>'   : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole/Compare To Constant'
 * '<S7>'   : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole/Compare To Constant1'
 * '<S8>'   : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole/Dec_controle'
 * '<S9>'   : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole/dec'
 * '<S10>'  : 'RUL_Model/RUL_Algo/RUL_Cycle_conrole/dec/ '
 */
#endif                                 /* RUL_Algo_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
