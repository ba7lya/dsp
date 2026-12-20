// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/TriangleGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>

SUITE(triangle_generator)
{
    // sample frequency is fixed at 1 kHz
    Aquila::triangle_generator gen(1000);

    TEST(Amplitude)
    {
        gen.set_amplitude(250).set_frequency(10).generate(100);
        auto min = *std::min_element(gen.begin(), gen.end());
        CHECK_EQUAL(-250, min);
    }

    TEST(SymmetricTriangle)
    {
        gen.set_width(0.5).set_amplitude(250).set_frequency(10).generate(100);
        auto min = *std::min_element(gen.begin(), gen.end());
        CHECK_EQUAL(-250, min);
    }

    TEST(UnevenPeriod)
    {
        gen.set_width(0.5).set_amplitude(250).set_frequency(13).generate(100);
        auto min = *std::min_element(gen.begin(), gen.end());
        CHECK_EQUAL(-250, min);
    }
}
