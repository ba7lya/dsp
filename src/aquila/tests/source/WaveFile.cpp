// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/SignalSource.h"
#include "aquila/source/WaveFile.h"
#include "aquila/source/FramesCollection.h"
#include "constants.h"
#include "UnitTest++/UnitTest++.h"
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>


SUITE(wave_file)
{
    TEST(Filename)
    {
        std::string filename(Aquila_TEST_WAVEFILE_8B_MONO);
        Aquila::wave_file wav(filename);
        CHECK(filename == wav.get_filename());
    }

    TEST(AudioLength)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(103u, wav.get_audio_length());
    }

    TEST(BitsPerSample8)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(8, wav.get_bits_per_sample());
    }

    TEST(BitsPerSample16)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_MONO);
        CHECK_EQUAL(16u, wav.get_bits_per_sample());
    }

    TEST(BytesPerSample8Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(1u, wav.get_bytes_per_sample());
    }

    TEST(BytesPerSample8Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_STEREO);
        CHECK_EQUAL(2u, wav.get_bytes_per_sample());
    }

    TEST(BytesPerSample16Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_MONO);
        CHECK_EQUAL(2u, wav.get_bytes_per_sample());
    }

    TEST(BytesPerSample16Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_STEREO);
        CHECK_EQUAL(4u, wav.get_bytes_per_sample());
    }

    TEST(OtherStereoChannel)
    {
        Aquila::wave_file wavLeft(Aquila_TEST_WAVEFILE_16B_STEREO);
        Aquila::wave_file wavRight(Aquila_TEST_WAVEFILE_16B_STEREO, Aquila::RIGHT);
        CHECK_EQUAL(wavLeft.get_samples_count(), wavRight.get_samples_count());
    }

    TEST(BytesPerSecond)
    {
        std::vector<std::string> filenames;
        filenames.push_back(Aquila_TEST_WAVEFILE_8B_MONO);
        filenames.push_back(Aquila_TEST_WAVEFILE_8B_STEREO);
        filenames.push_back(Aquila_TEST_WAVEFILE_16B_MONO);
        filenames.push_back(Aquila_TEST_WAVEFILE_16B_STEREO);
        std::for_each(
            std::begin(filenames),
            std::end(filenames),
            [] (std::string filename) {
                Aquila::wave_file wav(filename);
                unsigned int expected = static_cast<unsigned int>(
                    wav.get_sample_frequency() * wav.get_bytes_per_sample()
                );
                CHECK_EQUAL(expected, wav.get_bytes_per_sec());
            }
        );
    }

    TEST(Channels8Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(1, wav.get_channels_num());
        CHECK(wav.is_mono());
        CHECK(!wav.is_stereo());
    }

    TEST(Channels8Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_STEREO);
        CHECK_EQUAL(2, wav.get_channels_num());
        CHECK(!wav.is_mono());
        CHECK(wav.is_stereo());
    }

    TEST(Channels16Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_MONO);
        CHECK_EQUAL(1, wav.get_channels_num());
        CHECK(wav.is_mono());
        CHECK(!wav.is_stereo());
    }

    TEST(Channels16Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_STEREO);
        CHECK_EQUAL(2, wav.get_channels_num());
        CHECK(!wav.is_mono());
        CHECK(wav.is_stereo());
    }

    TEST(SampleFrequency)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(44100, wav.get_sample_frequency());
    }

    TEST(WaveSize8Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(4552u, wav.get_wave_size());
    }

    TEST(WaveSize16Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_STEREO);
        CHECK_EQUAL(18208u, wav.get_wave_size());
    }

    TEST(SamplesCount8Mono)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        CHECK_EQUAL(4552u, wav.get_samples_count());
    }

    TEST(SamplesCount16Stereo)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_16B_STEREO);
        CHECK_EQUAL(4552u, wav.get_samples_count());
    }

    TEST(ToArray)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        const Aquila::SampleType* arr = wav.to_array();
        CHECK_EQUAL(wav.sample(0), arr[0]);
    }

    TEST(FramesCount1)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 0, 0);
        CHECK_EQUAL(0u, frames.count());
    }

    TEST(FramesCount2)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 10, 0);
        CHECK_EQUAL(10u, frames.count());
    }

    TEST(FramesCount3)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 20, 0);
        CHECK_EQUAL(5u, frames.count());
    }

    TEST(FramesCount4)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 0, 0.5);
        CHECK_EQUAL(0u, frames.count());
    }

    TEST(FramesCount5)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 10, 0.5);
        CHECK_EQUAL(19u, frames.count());
    }

    TEST(FramesCount6)
    {
        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_8B_MONO);
        auto frames = Aquila::frames_collection::create_from_duration(wav, 20, 0.66);
        CHECK_EQUAL(13u, frames.count());
    }

    TEST(Save8bit)
    {
        Aquila::wave_file inputWav(Aquila_TEST_WAVEFILE_8B_MONO);
        Aquila::wave_file::save(inputWav, Aquila_TEST_WAVEFILE_OUTPUT);

        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_OUTPUT);
        CHECK_EQUAL(inputWav.get_sample_frequency(), wav.get_sample_frequency());
        CHECK_EQUAL(8, wav.get_bits_per_sample());
        CHECK_EQUAL(inputWav.get_samples_count(), wav.get_samples_count());
    }

    TEST(Save16bit)
    {
        Aquila::wave_file inputWav(Aquila_TEST_WAVEFILE_16B_MONO);
        Aquila::wave_file::save(inputWav, Aquila_TEST_WAVEFILE_OUTPUT);

        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_OUTPUT);
        CHECK_EQUAL(inputWav.get_sample_frequency(), wav.get_sample_frequency());
        CHECK_EQUAL(16, wav.get_bits_per_sample());
        CHECK_EQUAL(inputWav.get_samples_count(), wav.get_samples_count());
    }

    TEST(SaveArray)
    {
        const std::size_t SIZE = 10;
        Aquila::SampleType testArray[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        Aquila::signal_source data(testArray, SIZE, 22050);
        Aquila::wave_file::save(data, Aquila_TEST_WAVEFILE_OUTPUT);

        Aquila::wave_file wav(Aquila_TEST_WAVEFILE_OUTPUT);
        CHECK_EQUAL(22050, wav.get_sample_frequency());
        CHECK_EQUAL(16, wav.get_bits_per_sample());
        CHECK_EQUAL(SIZE, wav.get_samples_count());
        for (unsigned int i = 0; i < SIZE; ++i)
        {
            CHECK_EQUAL(testArray[i], wav.sample(i));
        }
    }
}
