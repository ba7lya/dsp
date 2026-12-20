// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file signal_generator.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Signal Generator using Time-Varying Room Impulse Responses
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#include <cmath>
#include <iostream>

#include "common.hxx"

using namespace ba7lya::dsp;

#define ROUND(x) ((x) >= 0 ? (long)((x) + 0.5) : (long)((x) - 0.5))

// Modulus operation
int mod(int a, int b) {
    int ret = a % b;
    if (ret < 0) { ret += b; }
    return ret;
}

double sinc(double x) {
    if (x == 0) { return (1.); }
    else { return (std::sin(x) / x); }
}

double sim_microphone(double x, double y, double z, double* angle, char mtype) {
    if (mtype == 'b' || mtype == 'c' || mtype == 's' || mtype == 'h') {
        double strength, vartheta, varphi, alpha;

        // Directivity pattern   alpha
        // ---------------------------
        // Bidirectional         0
        // Hypercardioid         0.25
        // Cardioid              0.5
        // Subcardioid           0.75
        // Omnidirectional       1

        switch (mtype) {
        case 'b': alpha = 0; break;
        case 'h': alpha = 0.25; break;
        case 'c': alpha = 0.5; break;
        case 's': alpha = 0.75; break;
        };

        vartheta = acos(z / sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2)));
        varphi = atan2(y, x);

        strength = sin(pi / 2 - angle[1]) * sin(vartheta) * cos(angle[0] - varphi)
                 + cos(pi / 2 - angle[1]) * cos(vartheta);
        strength = alpha + (1 - alpha) * strength;

        return strength;
    }
    else { return 1; }
}
