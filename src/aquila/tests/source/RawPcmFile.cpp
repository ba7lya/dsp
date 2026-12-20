// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/SignalSource.h"
#include "aquila/source/RawPcmFile.h"
#include "constants.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>
#include <cstdint>

template <typename Numeric> void save_pcm_test()
{
    const std::size_t SIZE = 10;
    Numeric testArray[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    Aquila::signal_source data(testArray, SIZE, 22050);
    Aquila::raw_pcm_file<Numeric>::save(data, Aquila_TEST_PCMFILE_OUTPUT);

    Aquila::raw_pcm_file<Numeric> pcm(Aquila_TEST_PCMFILE_OUTPUT, 22050);
    CHECK_EQUAL(SIZE, pcm.get_samples_count());
    for (unsigned int i = 0; i < SIZE; ++i)
    {
        CHECK_CLOSE(testArray[i], pcm.sample(i), 0.000001);
    }
}


SUITE(raw_pcm_file)
{
    TEST(SampleFrequency)
    {
        Aquila::raw_pcm_file<std::uint16_t> pcm(Aquila_TEST_PCMFILE, 22050);
        CHECK_EQUAL(22050, pcm.get_sample_frequency());
    }

    TEST(SamplesCount)
    {
        Aquila::raw_pcm_file<std::uint16_t> pcm(Aquila_TEST_PCMFILE, 22050);
        CHECK_EQUAL(4u, pcm.get_samples_count());
    }

    TEST(Sample)
    {
        Aquila::raw_pcm_file<std::uint16_t> pcm(Aquila_TEST_PCMFILE, 22050);
        CHECK_CLOSE(1.0, pcm.sample(0), 0.000001);
        CHECK_CLOSE(2.0, pcm.sample(1), 0.000001);
        CHECK_CLOSE(3.0, pcm.sample(2), 0.000001);
        CHECK_CLOSE(4.0, pcm.sample(3), 0.000001);
    }

    TEST(SaveArrayU8)
    {
        save_pcm_test<std::uint8_t>();
    }

    TEST(SaveArrayS8)
    {
        save_pcm_test<std::int8_t>();
    }

    TEST(SaveArrayU16)
    {
        save_pcm_test<std::uint16_t>();
    }

    TEST(SaveArrayS16)
    {
        save_pcm_test<std::int16_t>();
    }

    TEST(SaveArrayU32)
    {
        save_pcm_test<std::uint32_t>();
    }

    TEST(SaveArrayS32)
    {
        save_pcm_test<std::int32_t>();
    }

    TEST(SaveArrayU64)
    {
        save_pcm_test<std::uint64_t>();
    }

    TEST(SaveArrayS64)
    {
        save_pcm_test<std::int64_t>();
    }
}
