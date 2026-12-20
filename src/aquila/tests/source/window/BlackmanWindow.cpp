// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/window/BlackmanWindow.h"
#include "aquila/source/generator/SquareGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>

SUITE(blackman_window)
{
    TEST(ZeroAtEnds)
    {
        const std::size_t SIZE = 4;
        Aquila::blackman_window w(SIZE);
        CHECK_CLOSE(0.0, w.sample(0), 0.000001);
        CHECK_CLOSE(0.0, w.sample(SIZE - 1), 0.000001);
    }

    TEST(Multiplication)
    {
        const std::size_t SIZE = 1024;
        Aquila::square_generator generator(44100);
        generator.set_frequency(1000).set_amplitude(500).generate(SIZE);
        Aquila::blackman_window w(SIZE);
        auto result = generator * w;
        CHECK_CLOSE(0.0, result.sample(0), 0.000001);
        CHECK_CLOSE(0.0, result.sample(SIZE - 1), 0.000001);
    }
}

