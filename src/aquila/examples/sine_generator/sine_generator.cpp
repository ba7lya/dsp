// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/generator/SineGenerator.h"
#include "aquila/tools/TextPlot.h"

int main(int argc, char *argv[])
{
    Aquila::sine_generator generator(1000);
    generator.set_frequency(32).set_amplitude(255).generate(64);
    Aquila::text_plot plot("Sine wave");
    plot.plot(generator);

    // resize the generator
    generator.set_frequency(50).generate(32);
    plot.plot(generator);

    return 0;
}
