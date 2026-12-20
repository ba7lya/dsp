// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/PinkNoiseGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <ctime>

SUITE(pink_noise_generator)
{
    // sample frequency is fixed at 1 kHz
    Aquila::pink_noise_generator gen(1000);

    TEST(DoesNotOverrunAplitude)
    {
        std::srand(std::time(0));
        Aquila::SampleType amplitude = 1000;
        gen.set_amplitude(amplitude).generate(0xFFFF + 1);
        auto result = std::minmax_element(std::begin(gen), std::end(gen));
        CHECK(*result.first > -amplitude);
        CHECK(*result.second < amplitude);
    }

    TEST(ZeroMean)
    {
        std::srand(std::time(0));
        gen.set_amplitude(1).generate(0xFFFF + 1);
        auto mean = Aquila::mean(gen);
        CHECK_CLOSE(0.0, mean, 0.1);
    }
}
