// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file square_source.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include "wave_generator.hxx"

namespace ba7lya::dsp {

///
/// @brief Square-wave source
///
class square_source {
public:
    //! Constructor. Set frequency, mean, amplitude, and start phase
    square_source(double freq, double mean = 0.0, double ampl = 1.0, double inphase = 0.0);

    //! Return a single sample
    double operator()() { return sample(); }

    //! Get a sample vector.
    vec operator()(int n);
    //! Get a sample matrix.
    mat operator()(int h, int w);

private:
    double sample();
    double m, A, theta, dtheta;
};

square_source::square_source(double freq, double mean, double ampl, double inphase) {
    A = ampl;
    m = mean;
    theta = inphase / (2.0 * pi);
    dtheta = freq;
}

double square_source::sample() {
    double samp = theta < 0.5 ? 1.0 : -1.0;
    theta += dtheta;
    if (theta >= 1.0) { theta -= 1.0; }
    return samp;
}

vec square_source::operator()(int n) {
    vec v(n);
    for (int i = 0; i < n; i++) { v(i) = sample(); }
    return v;
}

mat square_source::operator()(int h, int w) {
    mat mm(h, w);
    int i, j;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) { mm(i, j) = sample(); }
    }
    return mm;
}

// 方波发生器
class square_wave_generator : public wave_generator {
public:
    using wave_generator::wave_generator;

    double generate_sample(double time) override {
        double phase = std::fmod(pi2 * freq * time + this->phase, pi2);
        return amplitude * (sin(phase) > 0 ? 1.0 : -1.0);
    }
};

} // namespace ba7lya::dsp
