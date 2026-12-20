// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file impulse_source.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief Impulse source
///
class impulse_source {
public:
    //! Constructor. Set frequency, amplitude and start phase
    impulse_source(double freq, double ampl = 1.0, double inphase = 0.0);

    //! Return a single sample
    double operator()() { return sample(); }

    //! Get a sample vector.
    vec operator()(int n);
    //! Get a sample matrix.
    mat operator()(int h, int w);

private:
    double sample();
    double A, pos, dtheta;
};

impulse_source::impulse_source(double freq, double ampl, double inphase) {
    A = ampl;
    pos = inphase / (2.0 * pi);
    dtheta = freq;
}

double impulse_source::sample() {
    double samp;
    if (pos >= 1.0) {
        samp = A;
        pos -= 1.0;
    }
    else {
        samp = 0.0;
        pos += dtheta;
    }
    return samp;
}

vec impulse_source::operator()(int n) {
    vec v(n);
    for (int i = 0; i < n; i++) { v(i) = sample(); }
    return v;
}

mat impulse_source::operator()(int h, int w) {
    mat m(h, w);
    int i, j;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) { m(i, j) = sample(); }
    }
    return m;
}

} // namespace ba7lya::dsp
