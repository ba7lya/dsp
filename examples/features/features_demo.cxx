#include <complex>
#include <iostream>
#include <vector>

#include "features.hxx"

int main() {
    const std::vector<float> timedata { 1.0F, -1.0F, 1.0F };
    const std::vector<std::complex<float>> spectrum {};
    const ba7lya::dsp::features::Input input {
        .samplerate = 1.0F,
        .timedata = timedata,
        .spectrum = spectrum,
        .fingerprint = {},
    };

    ba7lya::dsp::Env env {};
    std::cout << "peak_amplitude=" << ba7lya::dsp::features::peak_amplitude(env, input) << '\n';
    return 0;
}
