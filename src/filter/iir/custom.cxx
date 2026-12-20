// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file custom.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "custom.hxx"

#include "common.hxx"

namespace Iir {
namespace Custom {

void one_pole::setup(double scale, double pole, double zero) {
    set_one_pole(pole, zero);
    apply_scale(scale);
}

void two_pole::setup(
    double scale,
    double poleRho,
    double poleTheta,
    double zeroRho,
    double zeroTheta
) {
    complex_t pole = std::polar(poleRho, poleTheta);
    complex_t zero = std::polar(zeroRho, zeroTheta);

    set_two_pole(pole, zero, std::conj(pole), std::conj(zero));
    apply_scale(scale);
}

} // namespace Custom
} // namespace Iir
