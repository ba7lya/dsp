// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/filter/MelFilter.h"
#include "aquila/filter/MelFilterBank.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>
#include <vector>

template <std::size_t N>
void test_mel_filter_bank_output()
{
    Aquila::FrequencyType sampleFrequency = 44100.0;
    Aquila::mel_filter_bank filters(sampleFrequency, N);

    for (std::size_t k = 0; k < filters.size(); ++k)
    {
        // create a single spectral peak at middle frequency of k-th Mel filter
        Aquila::spectrum_type spectrum(N);
        Aquila::FrequencyType melFrequency = 100.0 + k * 100.0;
        Aquila::FrequencyType linearFrequency = Aquila::mel_filter::mel_to_linear(melFrequency);
        std::size_t peakNumber = N  * (linearFrequency / sampleFrequency);
        spectrum[peakNumber] = 5000.0;

        auto output = filters.apply_all(spectrum);
        CHECK(output[k] > 0);
    }
}


SUITE(mel_filter_bank)
{
    TEST(SampleFrequency)
    {
        Aquila::mel_filter_bank filters(22050, 2048);
        CHECK_EQUAL(22050, filters.get_sample_frequency());
    }

    TEST(SpectrumLength)
    {
        Aquila::mel_filter_bank filters(22050, 2048);
        CHECK_EQUAL(2048u, filters.get_spectrum_length());
    }

    TEST(FilterOutput1024)
    {
        test_mel_filter_bank_output<1024>();
    }

    TEST(FilterOutput2048)
    {
        test_mel_filter_bank_output<2048>();
    }

    TEST(FilterOutput4096)
    {
        test_mel_filter_bank_output<4096>();
    }
}
