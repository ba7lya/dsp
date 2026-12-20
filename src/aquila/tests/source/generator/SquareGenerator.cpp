// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SquareGenerator.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>

SUITE(square_generator)
{
    // sample frequency is fixed at 1 kHz
    Aquila::square_generator gen(1000);
    auto isPositive = [](double x) { return x > 0; };

    TEST(Amplitude)
    {
        gen.set_amplitude(250).set_frequency(10).generate(1000);
        auto max = *std::max_element(gen.begin(), gen.end());
        CHECK_EQUAL(250, max);
        auto min = *std::min_element(gen.begin(), gen.end());
        CHECK_EQUAL(-250, min);
    }

    TEST(UnipolarAmplitude)
    {
        gen.set_amplitude(250).set_frequency(10).generate(1000);
        auto getUnipolar = gen + 250;
        auto max = *std::max_element(getUnipolar.begin(), getUnipolar.end());
        CHECK_EQUAL(500, max);
        auto min = *std::min_element(getUnipolar.begin(), getUnipolar.end());
        CHECK_EQUAL(0, min);
    }

    // counts number of positive samples in generated signal
    TEST(DutyCycle05)
    {
        double duty = 0.5;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(500, samplesCount);
    }

    TEST(DutyCycle025)
    {
        double duty = 0.25;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(250, samplesCount);
    }

    TEST(DutyCycle075)
    {
        double duty = 0.75;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(750, samplesCount);
    }

    TEST(DutyCycle0)
    {
        double duty = 0.0;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(0, samplesCount);
    }

    TEST(DutyCycle1)
    {
        double duty = 1.0;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(1000, samplesCount);
    }

    TEST(DutyCycle001)
    {
        double duty = 0.01;
        gen.set_duty(duty).set_amplitude(1).set_frequency(10).generate(1000);
        int samplesCount = std::count_if(gen.begin(), gen.end(), isPositive);
        CHECK_EQUAL(10, samplesCount);
    }
}
