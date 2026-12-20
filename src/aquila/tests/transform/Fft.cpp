// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/transform/FftFactory.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>
#include <iterator>

unsigned int find_peak(std::size_t arraySize,
                      Aquila::FrequencyType sampleFrequency,
                      Aquila::FrequencyType signalFrequency)
{
    Aquila::sine_generator generator(sampleFrequency);
    generator.set_amplitude(64).set_frequency(signalFrequency).generate(arraySize);

    auto fft = Aquila::fft_factory::get_fft(arraySize);
    Aquila::spectrum_type spectrum = fft->fft(generator.to_array());

    // "iterator" pointing to highest spectrum peak (comparing by magnitude)
    // the pointer difference is the number of spectral peak
    auto peakPos = std::max_element(
        std::begin(spectrum),
        std::begin(spectrum) + arraySize / 2,
        [] (Aquila::ComplexType x, Aquila::ComplexType y) -> bool {
            return std::abs(x) < std::abs(y);
        }
    );

    unsigned int d = std::distance(std::begin(spectrum), peakPos);

    return d;
}

SUITE(fft_transform)
{
    TEST(SinePeakDetect1)
    {
        unsigned int peakPosition = find_peak(64, 8000, 1000);
        CHECK_EQUAL(8u, peakPosition);
    }

    TEST(SinePeakDetect2)
    {
        unsigned int peakPosition = find_peak(64, 8000, 2000);
        CHECK_EQUAL(16u, peakPosition);
    }

    TEST(SinePeakDetect3)
    {
        unsigned int peakPosition = find_peak(64, 8000, 3999);
        CHECK_EQUAL(31u, peakPosition);
    }

    TEST(SinePeakDetect4)
    {
        unsigned int peakPosition = find_peak(64, 8000, 1);
        CHECK_EQUAL(0u, peakPosition);
    }

    TEST(SinePeakDetect5)
    {
        unsigned int peakPosition = find_peak(1024, 8000, 1000);
        CHECK_EQUAL(128u, peakPosition);
    }

    TEST(SinePeakDetect6)
    {
        unsigned int peakPosition = find_peak(1024, 8000, 2000);
        CHECK_EQUAL(256u, peakPosition);
    }

    TEST(SinePeakDetect7)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 1000);
        CHECK_EQUAL(23u, peakPosition);
    }

    TEST(SinePeakDetect8)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 2000);
        CHECK_EQUAL(46u, peakPosition);
    }

    TEST(SinePeakDetect9)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 4567);
        CHECK_EQUAL(106u, peakPosition);
    }

    TEST(SinePeakDetect10)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 10000);
        CHECK_EQUAL(232u, peakPosition);
    }

    TEST(SinePeakDetect11)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 15000);
        CHECK_EQUAL(348u, peakPosition);
    }

    TEST(SinePeakDetect12)
    {
        unsigned int peakPosition = find_peak(1024, 44100, 21204);
        CHECK_EQUAL(492u, peakPosition);
    }
}
