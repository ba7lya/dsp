// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/source/FramesCollection.h"
#include "aquila/transform/Spectrogram.h"
#include "UnitTest++/UnitTest++.h"

void test_spectrum_peaks(std::size_t SIZE,
                       Aquila::FrequencyType sampleFrequency,
                       Aquila::FrequencyType testFrequency)
{
    Aquila::sine_generator generator(sampleFrequency);
    generator.set_frequency(testFrequency).set_amplitude(1).generate(SIZE);

    // divide into 4 frames
    const std::size_t samplesPerFrame = SIZE / 4;
    Aquila::frames_collection frames(generator, samplesPerFrame);
    CHECK_EQUAL(4u, frames.count());

    Aquila::spectrogram spectrogram(frames);

    // check all frames for a single spectral peak coming from the sine
    std::size_t halfLength = samplesPerFrame / 2;
    std::size_t expectedPeak = testFrequency * samplesPerFrame / sampleFrequency;
    std::vector<double> expected(halfLength);
    expected[expectedPeak] = halfLength * 1.0;
    for (std::size_t x = 0; x < spectrogram.get_frame_count(); ++x)
    {
        std::vector<double> absSpectrum(halfLength);
        for (std::size_t y = 0; y < halfLength; ++y)
        {
            absSpectrum[y] = std::abs(spectrogram.get_point(x, y));
        }
        CHECK_ARRAY_CLOSE(expected, absSpectrum, halfLength, 0.00001);
    }
}


SUITE(spectrogram)
{
    const std::size_t SIZE = 512;
    Aquila::FrequencyType sampleFrequency = 1024;

    TEST(Dimensions)
    {
        Aquila::sine_generator generator(sampleFrequency);
        generator.set_frequency(32).set_amplitude(1).generate(SIZE);

        // divide into 4 frames, 128 samples each
        Aquila::frames_collection frames(generator, SIZE / 4);
        CHECK_EQUAL(4u, frames.count());

        Aquila::spectrogram spectrogram(frames);
        CHECK_EQUAL(frames.count(), spectrogram.get_frame_count());
        CHECK_EQUAL(frames.frame(0).length(), spectrogram.get_spectrum_size());
    }

    TEST(SpectrumPeaks)
    {
        test_spectrum_peaks(256, 1024, 32);
        test_spectrum_peaks(1024, 1024, 32);
        test_spectrum_peaks(4096, 1024, 32);
    }
}
