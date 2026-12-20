// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/transform/Mfcc.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>


SUITE(mfcc)
{
    TEST(Sine9Coeffs)
    {
        const std::size_t NUM_FEATURES = 9;
        Aquila::sine_generator generator(2048);
        generator.set_amplitude(1).set_frequency(128).generate(2048);

        Aquila::mfcc mfcc(generator.get_samples_count());
        auto mfccValues = mfcc.calculate(generator, NUM_FEATURES);
        Aquila::SampleType expected[NUM_FEATURES] = {
            418.046, 200.327, 35.796, 485.892, 311.312, -111.424, 214.684, 311.887, -194.111
        };
        CHECK_ARRAY_CLOSE(expected, mfccValues, NUM_FEATURES, 0.001);
    }
}
