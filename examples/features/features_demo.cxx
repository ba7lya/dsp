// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <complex>
#include <exception>
#include <iostream>
#include <vector>

#include "features.hxx"

namespace {

int run() {
    const std::vector<float> timedata { 1.0F, -1.0F, 1.0F };
    const std::vector<std::complex<float>> spectrum {};
    const ba7lya::dsp::feature_input input {
        .samplerate_ = 1.0F,
        .timedata_ = timedata,
        .spectrum_ = spectrum,
        .fingerprint_ = {},
    };

    const ba7lya::dsp::environment env {};
    std::cout << "peak_amplitude=" << ba7lya::dsp::peak_amplitude(env, input) << '\n';
    return 0;
}

} // namespace

// NOLINTNEXTLINE(bugprone-exception-escape) - iostream failure may exit.
int main() {
    try {
        return run();
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    catch (...) {
        std::cerr << "unexpected error\n";
        return 1;
    }
}
