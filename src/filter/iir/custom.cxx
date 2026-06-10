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

void OnePole::setup(double scale, double pole, double zero) {
    setOnePole(pole, zero);
    applyScale(scale);
}

void TwoPole::setup(
    double scale,
    double poleRho,
    double poleTheta,
    double zeroRho,
    double zeroTheta
) {
    complex_t pole = std::polar(poleRho, poleTheta);
    complex_t zero = std::polar(zeroRho, zeroTheta);

    setTwoPole(pole, zero, std::conj(pole), std::conj(zero));
    applyScale(scale);
}

} // namespace Custom
} // namespace Iir
