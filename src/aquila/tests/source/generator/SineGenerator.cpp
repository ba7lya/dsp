// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>
#include <numeric>

SUITE(sine_generator)
{
    // sample frequency is fixed at 1 kHz
    Aquila::sine_generator gen(1000);

    TEST(ExactlyOnePeriod)
    {
        gen.set_amplitude(1).set_frequency(10).generate(100);
        CHECK_CLOSE(0.0, Aquila::mean(gen), 0.000001);
    }

    TEST(ExactlyTenPeriods)
    {
        gen.set_amplitude(1).set_frequency(100).generate(100);
        CHECK_CLOSE(0.0, Aquila::mean(gen), 0.000001);
    }
}
