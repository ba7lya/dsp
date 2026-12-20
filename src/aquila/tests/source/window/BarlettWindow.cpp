// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/window/BarlettWindow.h"
#include "aquila/source/generator/SquareGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>

SUITE(barlett_window)
{
    TEST(ZeroAtEnds)
    {
        const std::size_t SIZE = 4;
        Aquila::barlett_window w(SIZE);
        CHECK_CLOSE(0.0, w.sample(0), 0.000001);
        CHECK_CLOSE(0.0, w.sample(SIZE - 1), 0.000001);
    }

    TEST(Multiplication)
    {
        const std::size_t SIZE = 1024;
        Aquila::square_generator generator(44100);
        generator.set_frequency(1000).set_amplitude(500).generate(SIZE);
        Aquila::barlett_window w(SIZE);
        auto result = generator * w;
        CHECK_CLOSE(0.0, result.sample(0), 0.000001);
        CHECK_CLOSE(0.0, result.sample(SIZE - 1), 0.000001);
    }
}

