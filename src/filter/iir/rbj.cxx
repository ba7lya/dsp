// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file rbj.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "rbj.hxx"

#include "common.hx"

namespace Iir {
namespace RBJ {

void low_pass::setup_n(double cutoffFrequency, double q) {
    double w0 = 2 * doublePi * cutoffFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * q);
    double b0 = (1 - cs) / 2;
    double b1 = 1 - cs;
    double b2 = (1 - cs) / 2;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void high_pass::setup_n(double cutoffFrequency, double q) {
    double w0 = 2 * doublePi * cutoffFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * q);
    double b0 = (1 + cs) / 2;
    double b1 = -(1 + cs);
    double b2 = (1 + cs) / 2;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void band_pass1::setup_n(double centerFrequency, double bandWidth) {
    double w0 = 2 * doublePi * centerFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * bandWidth);
    double b0 = bandWidth * AL; // sn / 2;
    double b1 = 0;
    double b2 = -bandWidth * AL; //-sn / 2;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void band_pass2::setup_n(double centerFrequency, double bandWidth) {
    double w0 = 2 * doublePi * centerFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * bandWidth);
    double b0 = AL;
    double b1 = 0;
    double b2 = -AL;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void band_stop::setup_n(double centerFrequency, double bandWidth) {
    double w0 = 2 * doublePi * centerFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * bandWidth);
    double b0 = 1;
    double b1 = -2 * cs;
    double b2 = 1;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void iir_notch::setup_n(double centerFrequency, double q_factor) {
    double w0 = 2 * doublePi * centerFrequency;
    double cs = cos(w0);
    double r = exp(-(w0 / 2) / q_factor);
    double b0 = 1;
    double b1 = -2 * cs;
    double b2 = 1;
    double a0 = 1;
    double a1 = -2 * r * cs;
    double a2 = r * r;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void low_shelf::setup_n(double cutoffFrequency, double gainDb, double shelfSlope) {
    double A = pow(10, gainDb / 40);
    double w0 = 2 * doublePi * cutoffFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / 2 * ::std::sqrt((A + 1 / A) * (1 / shelfSlope - 1) + 2);
    double sq = 2 * sqrt(A) * AL;
    double b0 = A * ((A + 1) - (A - 1) * cs + sq);
    double b1 = 2 * A * ((A - 1) - (A + 1) * cs);
    double b2 = A * ((A + 1) - (A - 1) * cs - sq);
    double a0 = (A + 1) + (A - 1) * cs + sq;
    double a1 = -2 * ((A - 1) + (A + 1) * cs);
    double a2 = (A + 1) + (A - 1) * cs - sq;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void high_shelf::setup_n(double cutoffFrequency, double gainDb, double shelfSlope) {
    double A = pow(10, gainDb / 40);
    double w0 = 2 * doublePi * cutoffFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / 2 * ::std::sqrt((A + 1 / A) * (1 / shelfSlope - 1) + 2);
    double sq = 2 * sqrt(A) * AL;
    double b0 = A * ((A + 1) + (A - 1) * cs + sq);
    double b1 = -2 * A * ((A - 1) + (A + 1) * cs);
    double b2 = A * ((A + 1) + (A - 1) * cs - sq);
    double a0 = (A + 1) - (A - 1) * cs + sq;
    double a1 = 2 * ((A - 1) - (A + 1) * cs);
    double a2 = (A + 1) - (A - 1) * cs - sq;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void band_shelf::setup_n(double centerFrequency, double gainDb, double bandWidth) {
    double A = pow(10, gainDb / 40);
    double w0 = 2 * doublePi * centerFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn * sinh(doubleLn2 / 2 * bandWidth * w0 / sn);
    if (Iir::is_nan(AL)) {
        throw_invalid_argument("No solution available for these parameters.\n");
    }
    double b0 = 1 + AL * A;
    double b1 = -2 * cs;
    double b2 = 1 - AL * A;
    double a0 = 1 + AL / A;
    double a1 = -2 * cs;
    double a2 = 1 - AL / A;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

void all_pass::setup_n(double phaseFrequency, double q) {
    double w0 = 2 * doublePi * phaseFrequency;
    double cs = cos(w0);
    double sn = sin(w0);
    double AL = sn / (2 * q);
    double b0 = 1 - AL;
    double b1 = -2 * cs;
    double b2 = 1 + AL;
    double a0 = 1 + AL;
    double a1 = -2 * cs;
    double a2 = 1 - AL;
    set_coefficients(a0, a1, a2, b0, b1, b2);
}

} // namespace RBJ
} // namespace Iir
