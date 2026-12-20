// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/transform/FftFactory.h"
#include "aquila/tools/TextPlot.h"
#include <algorithm>
#include <functional>
#include <memory>

int main()
{
    // input signal parameters
    const std::size_t SIZE = 64;
    const Aquila::FrequencyType sampleFreq = 2000;
    const Aquila::FrequencyType f1 = 96, f2 = 813;
    const Aquila::FrequencyType f_lp = 500;

    Aquila::sine_generator sineGenerator1(sampleFreq);
    sineGenerator1.set_amplitude(32).set_frequency(f1).generate(SIZE);
    Aquila::sine_generator sineGenerator2(sampleFreq);
    sineGenerator2.set_amplitude(8).set_frequency(f2).set_phase(0.75).generate(SIZE);
    auto sum = sineGenerator1 + sineGenerator2;

    Aquila::text_plot plt("Signal waveform before filtration");
    plt.plot(sum);

    // calculate the FFT
    auto fft = Aquila::fft_factory::get_fft(SIZE);
    Aquila::spectrum_type spectrum = fft->fft(sum.to_array());
    plt.set_title("Signal spectrum before filtration");
    plt.plot_spectrum(spectrum);

    // generate a low-pass filter spectrum
    Aquila::spectrum_type filterSpectrum(SIZE);
    for (std::size_t i = 0; i < SIZE; ++i)
    {
        if (i < (SIZE * f_lp / sampleFreq))
        {
            // passband
            filterSpectrum[i] = 1.0;
        }
        else
        {
            // stopband
            filterSpectrum[i] = 0.0;
        }
    }
    plt.set_title("Filter spectrum");
    plt.plot_spectrum(filterSpectrum);

    // the following call does the multiplication of two spectra
    // (which is complementary to convolution in time domain)
    std::transform(
        std::begin(spectrum),
        std::end(spectrum),
        std::begin(filterSpectrum),
        std::begin(spectrum),
        [] (Aquila::ComplexType x, Aquila::ComplexType y) { return x * y; }
    );
    plt.set_title("Signal spectrum after filtration");
    plt.plot_spectrum(spectrum);

    // Inverse FFT moves us back to time domain
    double x1[SIZE];
    fft->ifft(spectrum, x1);
    plt.set_title("Signal waveform after filtration");
    plt.plot(x1, SIZE);

    return 0;
}
