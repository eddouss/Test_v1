/*
 * File: SOC_Estimator_ca.h
 *
 * Abstract: Tests assumptions in the generated code.
 */

#ifndef SOC_ESTIMATOR_CA_H
#define SOC_ESTIMATOR_CA_H

/* preprocessor validation checks */
#include "SOC_Estimator_ca_preproc.h"
#include "coder_assumptions_hwimpl.h"

/* variables holding test results */
extern CA_HWImpl_TestResults CA_SOC_Estimator_HWRes;
extern CA_PWS_TestResults CA_SOC_Estimator_PWSRes;

/* variables holding "expected" and "actual" hardware implementation */
extern const CA_HWImpl CA_SOC_Estimator_ExpHW;
extern CA_HWImpl CA_SOC_Estimator_ActHW;

/* entry point function to run tests */
void SOC_Estimator_caRunTests(void);

#endif                                 /* SOC_ESTIMATOR_CA_H */
