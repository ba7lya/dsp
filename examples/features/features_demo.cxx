// SPDX-License-Identifier: GPL-3.0-or-later

#include <complex>
#include <iostream>
#include <vector>

#include "features.hxx"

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
    std::cout << "peak_amplitude=" << ba7lya::dsp::peak_amplitude(env, input) << '\n';
    return 0;
}
