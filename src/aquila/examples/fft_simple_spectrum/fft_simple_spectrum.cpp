// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/transform/FftFactory.h"
#include "aquila/tools/TextPlot.h"

int main()
{
    // input signal parameters
    const std::size_t SIZE = 64;
    const Aquila::FrequencyType sampleFreq = 2000, f1 = 125, f2 = 700;

    Aquila::sine_generator sine1(sampleFreq);
    sine1.set_amplitude(32).set_frequency(f1).generate(SIZE);
    Aquila::sine_generator sine2(sampleFreq);
    sine2.set_amplitude(8).set_frequency(f2).set_phase(0.75).generate(SIZE);
    auto sum = sine1 + sine2;

    Aquila::text_plot plot("Input signal");
    plot.plot(sum);

    // calculate the FFT
    auto fft = Aquila::fft_factory::get_fft(SIZE);
    Aquila::spectrum_type spectrum = fft->fft(sum.to_array());

    plot.set_title("Spectrum");
    plot.plot_spectrum(spectrum);

    return 0;
}
