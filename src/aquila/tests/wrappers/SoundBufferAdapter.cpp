// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/generator/SineGenerator.h"
#include "aquila/wrappers/SoundBufferAdapter.h"
#include "UnitTest++/UnitTest++.h"


SUITE(sound_buffer_adapter)
{
    TEST(Empty)
    {
        Aquila::sound_buffer_adapter buffer;
        CHECK_EQUAL(0u, buffer.getSampleCount());
    }

    TEST(NumSamples)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        Aquila::sound_buffer_adapter buffer(generator);
        CHECK_EQUAL(generator.length(), buffer.getSampleCount());
    }

    TEST(SampleFrequency)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        Aquila::sound_buffer_adapter buffer(generator);
        CHECK_EQUAL(static_cast<unsigned int>(generator.get_sample_frequency()), buffer.getSampleRate());
    }

    TEST(Copy)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        Aquila::sound_buffer_adapter buffer(generator);
        Aquila::sound_buffer_adapter buffer2(buffer);
        CHECK_EQUAL(generator.length(), buffer2.getSampleCount());
    }
}
