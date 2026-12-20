// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/window/GaussianWindow.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>

SUITE(gaussian_window)
{
    TEST(NonZeroAtEnds)
    {
        const std::size_t SIZE = 4;
        Aquila::gaussian_window w(SIZE);
        CHECK(w.sample(0) > 0.000001);
        CHECK(w.sample(SIZE - 1) > 0.000001);
    }
}
