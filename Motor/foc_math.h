#ifndef __FOC_MATH_H__
#define __FOC_MATH_H__

#include "foc_global.h"

void foc_svm(float alpha, float beta, float max_mod, uint32_t PWMFullDutyCycle,
				uint32_t* tAout, uint32_t* tBout, uint32_t* tCout, uint32_t *svm_sector);
void Anti_Park( float Vq, float Vd, float angle, float *alpha, float *beta );
void utils_fast_sincos_better(float angle, float *sin, float *cos);

#endif
