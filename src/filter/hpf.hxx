// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file hpf.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief High-pass filter
///
class hpf {
public:
    hpf();
    ~hpf();

    // High-pass filter the impulse response
    void apply(double* imp, int row_idx, int nsamples) {
        double* Y = new double[3];
        double X0;

        for (int idx = 0; idx < 3; idx++) { Y[idx] = 0; }
        for (int idx = 0; idx < nsamples; idx++) {
            X0 = imp[row_idx + nsamples * idx];
            Y[2] = Y[1];
            Y[1] = Y[0];
            Y[0] = B1 * Y[1] + B2 * Y[2] + X0;
            imp[row_idx + nsamples * idx] = Y[0] + A1 * Y[1] + R1 * Y[2];
        }

        delete[] Y;
    }

private:
    double W;
    double R1;
    double B1;
    double B2;
    double A1;
};

} // namespace ba7lya::dsp
