// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file fir.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>
#include <cstdlib>
#include <iostream>

struct fir {
    int coefBLen;
    float* coefsB;
    float* dlyX;
};

void fir_init(fir* fir, int coefBLen, float* coefsB);
float fir_filt(fir* fir, int input);

void fir_init(fir* fir, int coefBLen, float* coefsB) {
    fir->coefBLen = coefBLen;
    fir->coefsB = (float*)malloc(fir->coefBLen * 4);
    fir->dlyX = (float*)malloc(fir->coefBLen * 4);
    for (int i = 0; i < fir->coefBLen; i++) { fir->dlyX[i] = 0.0; }
    fir->coefsB = coefsB;
}

float fir_filt(fir* fir, int input) {
    float acc = 0.0;
    fir->dlyX[0] = input;
    for (int i = 0; i < fir->coefBLen; i++) { acc += fir->coefsB[i] * fir->dlyX[i]; }
    for (int i = (fir->coefBLen) - 1; i > 0; i--) { fir->dlyX[i] = fir->dlyX[i - 1]; }
    return acc;
}
