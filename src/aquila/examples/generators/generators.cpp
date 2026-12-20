// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/generator/WhiteNoiseGenerator.h"
#include "aquila/source/generator/PinkNoiseGenerator.h"
#include "aquila/tools/TextPlot.h"
#include <cstdlib>
#include <ctime>

int main(int argc, char *argv[])
{
    // seed the random number generator
    std::srand(std::time(0));

    Aquila::white_noise_generator white(1000);
    white.set_amplitude(1024).generate(64);
    Aquila::text_plot plot("White noise");
    plot.plot(white);

    Aquila::pink_noise_generator pink(1000);
    pink.set_amplitude(1024).generate(64);
    plot.set_title("Pink noise");
    plot.plot(pink);

    return 0;
}
