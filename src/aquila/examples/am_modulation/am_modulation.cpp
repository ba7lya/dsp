// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/source/generator/TriangleGenerator.h"
#include "aquila/tools/TextPlot.h"
#include <cstddef>

int main(int argc, char *argv[])
{
    const std::size_t SIZE = 64;
    const Aquila::FrequencyType sampleFrequency = 10000;
    Aquila::text_plot plot;

    Aquila::sine_generator input(sampleFrequency);
    input.set_amplitude(3).set_frequency(160).generate(SIZE);
    plot.set_title("Input signal - a \"slow\" sine wave");
    plot.plot(input);

    Aquila::sine_generator carrier(sampleFrequency);
    carrier.set_frequency(1000).set_amplitude(10).generate(SIZE);
    plot.set_title("Carrier wave");
    plot.plot(carrier);

    // double-sideband, suppressed carrier AM modulation
    auto modulated = carrier * input;
    plot.set_title("Modulated signal");
    plot.plot(modulated);

    return 0;
}
