// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/generator/SquareGenerator.h"
#include "aquila/tools/TextPlot.h"

int main(int argc, char *argv[])
{
    Aquila::square_generator generator(1000);
    generator.set_frequency(125).set_amplitude(255).generate(64);
    Aquila::text_plot plot("Square wave");
    plot.plot(generator);

    generator.set_duty(0.25).generate(64);
    plot.set_title("Square wave, duty cycle = 25%");
    plot.plot(generator);

    generator.set_duty(0.75).generate(64);
    plot.set_title("Square wave, duty cycle = 75%");
    plot.plot(generator);

    return 0;
}
