// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/filter/MelFilter.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>


SUITE(mel_filter)
{
    TEST(Roundtrip)
    {
        Aquila::FrequencyType frequency = 1000.0;
        auto melFrequency = Aquila::mel_filter::linear_to_mel(frequency);
        auto linearFrequency = Aquila::mel_filter::mel_to_linear(melFrequency);
        CHECK_CLOSE(frequency, linearFrequency, 0.00001);
    }

    TEST(SampleFrequency)
    {
        Aquila::FrequencyType sampleFrequency = 44100.0;
        Aquila::mel_filter filter(sampleFrequency);
        CHECK_EQUAL(sampleFrequency, filter.get_sample_frequency());
    }

    TEST(Assignment)
    {
        Aquila::FrequencyType sampleFrequency = 44100.0;
        Aquila::mel_filter filter(sampleFrequency);
        Aquila::mel_filter other(1000.0);
        other = filter;
        CHECK_EQUAL(44100.0, other.get_sample_frequency());
    }

    TEST(OutsideTriangle)
    {
        Aquila::FrequencyType sampleFrequency = 44100.0;
        const std::size_t N = 2048;

        // single spectral peak at highest frequency
        Aquila::spectrum_type spectrum(N);
        spectrum[N / 2 - 1] = 5000;

        // 0-th filter for lowest frequencies
        Aquila::mel_filter filter(sampleFrequency);
        filter.create_filter(0, 200, N);
        double output = filter.apply(spectrum);
        CHECK_CLOSE(0.0, output, 0.000001);
    }

    TEST(InsideTriangle)
    {
        Aquila::FrequencyType sampleFrequency = 44100.0;
        const std::size_t N = 2048;

        // create a single spectral peak at middle frequency of 0-th Mel filter
        Aquila::spectrum_type spectrum(N);
        Aquila::FrequencyType melFrequency = 100.0;
        Aquila::FrequencyType linearFrequency = Aquila::mel_filter::mel_to_linear(melFrequency);
        std::size_t peakNumber = N  * (linearFrequency / sampleFrequency);
        spectrum[peakNumber] = 5000.0;

        // 0-th filter for lowest frequencies
        Aquila::mel_filter filter(sampleFrequency);
        filter.create_filter(0, 200, N);
        double output = filter.apply(spectrum);
        CHECK_CLOSE(5000.0, output, 100);
    }
}
