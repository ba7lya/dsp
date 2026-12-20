// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/WhiteNoiseGenerator.h"
#include "aquila/transform/Dft.h"
#include "aquila/transform/AquilaFft.h"
#include "aquila/transform/OouraFft.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

double difference(Aquila::spectrum_type correct, Aquila::spectrum_type checked)
{
    double val = 0.0;
    for (std::size_t i = 0; i < correct.size(); ++i)
    {
        val += std::abs(correct[i] - checked[i]);
    }

    return std::abs(val);
}

int main()
{
    const Aquila::FrequencyType sampleFrequency = 8000.0;

    std::cout << "    N    |    Aquila FFT    |     Ooura      \n"
                 "---------+------------------+----------------\n";
    for (int power = 1; power <= 10; ++power)
    {
        std::size_t N = 1 << power;
        Aquila::white_noise_generator source(sampleFrequency);
        source.set_amplitude(1024).generate(N);

        // reference spectrum calculated using DFT
        Aquila::dft dft(N);
        Aquila::spectrum_type dftSpectrum = dft.fft(source.to_array());

        // Aquila custom algorithm
        Aquila::aquila_fft myFft(N);
        Aquila::spectrum_type aquilaSpectrum = myFft.fft(source.to_array());

        // Ooura algorithm
        Aquila::ooura_fft oouraFft(N);
        Aquila::spectrum_type oouraSpectrum = oouraFft.fft(source.to_array());

        std::cout << "  " << std::left << std::setw(7) << N <<
                     "|  " << std::setw(16) <<
                     difference(dftSpectrum, aquilaSpectrum) <<
                     "|  " << std::setw(16) <<
                     difference(dftSpectrum, oouraSpectrum) << "\n";
    }

    return 0;
}
