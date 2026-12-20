// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/SignalSource.h"
#include "aquila/source/Frame.h"
#include "UnitTest++/UnitTest++.h"


SUITE(frame)
{
    const int SIZE = 10;
    Aquila::SampleType testArray[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    Aquila::signal_source data(testArray, SIZE, 22050);

    TEST(BitsPerSample)
    {
        Aquila::frame frame(data, 0, 1);
        CHECK_EQUAL(8 * sizeof(Aquila::SampleType), frame.get_bits_per_sample());
    }

    TEST(SampleFrequency)
    {
        Aquila::frame frame(data, 0, 1);
        CHECK_EQUAL(data.get_sample_frequency(), frame.get_sample_frequency());
    }

    TEST(Copying)
    {
        Aquila::frame frame(data, 0, 3);
        Aquila::frame frameCopy(frame);
        CHECK_EQUAL(3u, frameCopy.get_samples_count());
        CHECK_EQUAL(2, frameCopy.sample(2));
    }

    TEST(Assignment)
    {
        Aquila::frame frame(data, 0, 3);
        Aquila::frame otherFrame(data, 3, 6);
        otherFrame = frame;
        CHECK_EQUAL(3u, otherFrame.get_samples_count());
        CHECK_EQUAL(2, otherFrame.sample(2));
    }

    TEST(ArrayOffset)
    {
        Aquila::frame frame(data, 5, 8);
        const Aquila::SampleType* frameArray = frame.to_array();
        CHECK_EQUAL(5, frameArray - data.to_array());
    }

    TEST(Sample1)
    {
        Aquila::frame frame(data, 0, 10);
        CHECK_EQUAL(0, frame.sample(0));
    }

    TEST(Sample2)
    {
        Aquila::frame frame(data, 1, 10);
        CHECK_EQUAL(1, frame.sample(0));
    }

    TEST(Sample3)
    {
        Aquila::frame frame(data, 2, 10);
        CHECK_EQUAL(4, frame.sample(2));
    }

    TEST(Sample4)
    {
        Aquila::frame frame(data, 9, 10);
        CHECK_EQUAL(9, frame.sample(0));
    }

    TEST(Sample5)
    {
        Aquila::frame frame(data, 6, 7);
        CHECK_EQUAL(7, frame.sample(1));
    }

    TEST(SampleCount1)
    {
        Aquila::frame frame(data, 0, 1);
        CHECK_EQUAL(1u, frame.get_samples_count());
    }

    TEST(SampleCount2)
    {
        Aquila::frame frame(data, 0, 4);
        CHECK_EQUAL(4u, frame.get_samples_count());
    }

    TEST(SampleCount3)
    {
        Aquila::frame frame(data, 0, 10);
        CHECK_EQUAL(10u, frame.get_samples_count());
    }

    TEST(SampleCount4)
    {
        Aquila::frame frame(data, 0, 15);
        CHECK_EQUAL(10u, frame.get_samples_count());
    }

    TEST(SampleCount5)
    {
        Aquila::frame frame(data, 9, 20);
        CHECK_EQUAL(1u, frame.get_samples_count());
    }
}
