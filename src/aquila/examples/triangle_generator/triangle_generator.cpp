// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/generator/TriangleGenerator.h"
#include "aquila/tools/TextPlot.h"

int main(int argc, char *argv[])
{
    Aquila::triangle_generator generator(1000);
    generator.set_frequency(25).set_amplitude(255).generate(64);
    Aquila::text_plot plot("Sawtooth wave");
    plot.plot(generator);

    generator.set_width(0.5).generate(64);
    plot.set_title("Triangle wave, slope width = 50%");
    plot.plot(generator);

    generator.set_width(0.18).generate(64);
    plot.set_title("Triangle wave, slope width = 18%");
    plot.plot(generator);

    return 0;
}
