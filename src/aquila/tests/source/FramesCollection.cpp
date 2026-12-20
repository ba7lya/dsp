// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/SignalSource.h"
#include "aquila/source/Frame.h"
#include "aquila/source/FramesCollection.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>

bool equal_samples(Aquila::frame frame, Aquila::SampleType arr[])
{
    return std::equal(std::begin(frame), std::end(frame), arr);
}

SUITE(frames_collection)
{
    const int SIZE = 10;
    Aquila::SampleType testArray[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    Aquila::FrequencyType sampleFrequency = 100;
    Aquila::signal_source data(testArray, SIZE, sampleFrequency);

    TEST(Empty)
    {
        Aquila::frames_collection frames;
        CHECK_EQUAL(0u, frames.get_samples_per_frame());
        CHECK_EQUAL(0u, frames.count());
    }

    TEST(EmptyWhenZeroSamples)
    {
        Aquila::frames_collection frames(data, 0);
        CHECK_EQUAL(0u, frames.get_samples_per_frame());
        CHECK_EQUAL(0u, frames.count());
    }

    TEST(FiveSamplesPerFrame)
    {
        Aquila::frames_collection frames(data, 5);
        CHECK_EQUAL(5u, frames.get_samples_per_frame());
        CHECK_EQUAL(2u, frames.count());
        Aquila::SampleType arr0[5] = {0, 1, 2, 3, 4};
        CHECK(equal_samples(frames.frame(0), arr0));
        Aquila::SampleType arr1[5] = {5, 6, 7, 8, 9};
        CHECK(equal_samples(frames.frame(1), arr1));
    }

    TEST(TwoSamplesPerFrame)
    {
        Aquila::frames_collection frames(data, 2);
        CHECK_EQUAL(2u, frames.get_samples_per_frame());
        CHECK_EQUAL(5u, frames.count());
        Aquila::SampleType arr[2] = {0, 1};
        CHECK(equal_samples(frames.frame(0), arr));
    }

    TEST(OneSamplePerFrame)
    {
        Aquila::frames_collection frames(data, 1);
        CHECK_EQUAL(1u, frames.get_samples_per_frame());
        CHECK_EQUAL(10u, frames.count());
        Aquila::SampleType arr[1] = {0};
        CHECK(equal_samples(frames.frame(0), arr));
    }

    TEST(AllSamplesPerFrame)
    {
        Aquila::frames_collection frames(data, 10);
        CHECK_EQUAL(10u, frames.get_samples_per_frame());
        CHECK_EQUAL(1u, frames.count());
        Aquila::SampleType arr[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        CHECK(equal_samples(frames.frame(0), arr));
    }

    TEST(MoreThanHalfSamplesPerFrame)
    {
        Aquila::frames_collection frames(data, 7);
        CHECK_EQUAL(7u, frames.get_samples_per_frame());
        CHECK_EQUAL(1u, frames.count());
        Aquila::SampleType arr[7] = {0, 1, 2, 3, 4, 5, 6};
        CHECK(equal_samples(frames.frame(0), arr));
    }

    TEST(TooManySamplesPerFrame)
    {
        Aquila::frames_collection frames(data, 11);
        CHECK_EQUAL(0u, frames.count());
    }

    TEST(Iteration)
    {
        Aquila::frames_collection frames(data, 2);
        for (auto it = frames.begin(); it != frames.end(); it++)
        {
            CHECK_EQUAL(2u, it->length());
        }
    }

    TEST(Duration)
    {
        // sampling at 100 Hz -> 10 miliseconds is 1 sample
        auto frames = Aquila::frames_collection::create_from_duration(data, 10);
        CHECK_EQUAL(10u, frames.count());
    }

    TEST(Duration2)
    {
        // sampling at 100 Hz -> 50 miliseconds is 5 samples
        auto frames = Aquila::frames_collection::create_from_duration(data, 50);
        CHECK_EQUAL(2u, frames.count());
    }

    TEST(DurationWithOverlap)
    {
        // sampling at 100 Hz -> 50 miliseconds is 5 samples
        // 80% overlap -> 4 common samples between consecutive frames
        // frame data:  0  1  2  3  4  5  6  7  8  9
        // frame 0:    |             |
        // frame 1:       |             |
        // frame 2:          |             |
        // frame 3:             |             |
        // frame 4:                |             |
        // frame 5:                   |              |
        auto frames = Aquila::frames_collection::create_from_duration(data, 50, 0.8);
        CHECK_EQUAL(6u, frames.count());
    }

    TEST(ApplySimpleFunction)
    {
        Aquila::frames_collection frames(data, 5);
        auto energies = frames.apply<double>(Aquila::mean);
        double expected[2] = {2.0, 7.0};
        CHECK_ARRAY_CLOSE(expected, energies, 2, 0.000001);
    }

    TEST(ApplyLambda)
    {
        Aquila::frames_collection frames(data, 5);
        auto maximums = frames.apply<Aquila::SampleType>(
            [&](const Aquila::signal_source& s) {
                return *std::max_element(s.begin(), s.end());
            }
        );
        Aquila::SampleType expected[2] = {4.0, 9.0};
        CHECK_ARRAY_CLOSE(expected, maximums, 2, 0.000001);
    }

    TEST(ApplyMemberFunction)
    {
        Aquila::frames_collection frames(data, 5);
        auto lengths = frames.apply<std::size_t>(
#ifdef _MSC_VER
            std::mem_fn(&Aquila::signal_source::get_samples_count)
#else
            &Aquila::signal_source::get_samples_count
#endif // _MSC_VER
        );
        std::size_t expected[2] = {5, 5};
        CHECK_ARRAY_EQUAL(expected, lengths, 2);
    }
}
