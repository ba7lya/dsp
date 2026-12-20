// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <ba7lya/dsp/features.hxx>
#include <complex>
#include <vector>

int main() {
    const std::vector<float> timedata { 1.0F, -1.0F, 1.0F };
    const std::vector<std::complex<float>> spectrum {};
    const ba7lya::dsp::feature_input input {
        .samplerate_ = 1.0F,
        .timedata_ = timedata,
        .spectrum_ = spectrum,
        .fingerprint_ = {},
    };
    ba7lya::dsp::environment env {};

    const auto peak = ba7lya::dsp::peak_amplitude(env, input);
    const auto rms = ba7lya::dsp::rms(env, input);
    return (peak == 1.0F && rms > 0.0F) ? 0 : 1;
}
