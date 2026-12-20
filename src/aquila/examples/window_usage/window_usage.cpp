// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/window/HammingWindow.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/tools/TextPlot.h"

int main(int argc, char *argv[])
{
    const std::size_t LENGTH = 65;
    Aquila::text_plot plot;

    Aquila::sine_generator generator(1000);
    generator.set_frequency(84).set_amplitude(1024).generate(LENGTH);
    plot.set_title("Sine wave before windowing");
    plot.plot(generator);

    Aquila::hamming_window window(LENGTH);
    auto result = generator * window;
    plot.set_title("Sine wave after windowing");
    plot.plot(result);

    return 0;
}
