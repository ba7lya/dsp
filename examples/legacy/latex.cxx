// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file latex.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-14
/// @copyright Copyright (c) 2026
///

#include "sigpack.h"

using namespace arma;
using namespace ba7lya::dsp;

int main() {
    int N = 512;
    vec x(N), y(N);
    gplot gp;
    x = linspace(-5, 5, N);
    y = exp(-(x - 1) % (x - 1) / datum::pi);

    gp.set_output("test.tex");
    gp.label(-4, 0.5, " $f(x)=e^{-\\\\frac{(x-1)^2}{\\\\pi}} $");
    gp.xlim(-5, 5);
    gp.plot_add(x, y, "");
    gp.plot_show();
    return 0;
}
