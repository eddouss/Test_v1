#include <stdlib.h>
#include <stdio.h>
#include <float.h>
#include <math.h>
#include "MeanMaxMin.h"

/* S-function implementation for calculating Min, Max, and Mean values */
void MeanMaxMin(float* u, float StartChart, float EndChart, float* y)
{
    /* Convert float indices to integers (with rounding) */
    int startIdx = (int)roundf(StartChart); 
    int endIdx = (int)roundf(EndChart);
    if(startIdx<0){
        startIdx=0;
    }
    int Delta = endIdx - startIdx;
    
    float* Chart1 = &u[startIdx];
    
    /* Initialize min and max */
    float minA = FLT_MAX;
    float maxA = -FLT_MAX;
    float sum = 0.0f;
    
    /* Calculate min, max, and sum */
    for (int i = 0; i <= Delta; i++) {
        float val = Chart1[i];
        if (val < minA) minA = val;
        if (val > maxA) maxA = val;
        sum += val;
    }
    
    /* Calculate mean */
    float Meanvalue;
    if (Delta != 0) {
        Meanvalue = sum / (Delta + 1); /* +1 because endIdx-startIdx+1 elements */
    } else {
        Meanvalue = Chart1[0];
    }
    
    /* Store results in output array */
    y[0] = minA;
    y[1] = maxA;
    y[2] = Meanvalue;
}