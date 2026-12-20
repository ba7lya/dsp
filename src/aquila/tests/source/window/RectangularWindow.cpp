// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/window/RectangularWindow.h"
#include "aquila/source/generator/SquareGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>

SUITE(rectangular_window)
{
    TEST(SampleValue)
    {
        const std::size_t SIZE = 4;
        Aquila::rectangular_window w(SIZE);
        Aquila::SampleType expected[SIZE] = {1.0, 1.0, 1.0, 1.0};
        CHECK_ARRAY_CLOSE(expected, w.to_array(), SIZE, 0.000001);
    }

    TEST(Multiplication)
    {
        const std::size_t SIZE = 1024;
        Aquila::square_generator generator(44100);
        generator.set_frequency(1000).set_amplitude(500).generate(SIZE);
        Aquila::rectangular_window w(SIZE);
        auto result = generator * w;
        CHECK_ARRAY_CLOSE(generator.to_array(), result.to_array(), SIZE, 0.00001);
    }
}
