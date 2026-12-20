// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file PinkNoiseGenerator.cpp
 *
 * Pink noise generator.
 *
 * This file is part of the Aquila DSP library.
 * Aquila is free software, licensed under the MIT/X11 License. A copy of
 * the license is provided with the library in the LICENSE file.
 *
 * @package Aquila
 * @version 3.0.0-dev
 * @author Zbigniew Siciarz
 * @date 2007-2014
 * @license http://www.opensource.org/licenses/mit-license.php MIT
 * @since 3.0.0
 */

#include "PinkNoiseGenerator.h"
#include "../../functions.h"

namespace Aquila
{
    /**
     * Creates the generator object.
     *
     * @param sampleFrequency sample frequency of the signal
     */
    pink_noise_generator::pink_noise_generator(FrequencyType sampleFrequency):
        generator(sampleFrequency), key(0), maxKey(0xFFFF)
    {
    }

    /**
     * Fills the buffer with generated pink noise samples.
     *
     * @param samplesCount how many samples to generate
     */
    void pink_noise_generator::generate(std::size_t samplesCount)
    {
        m_data.resize(samplesCount);

        // Voss algorithm initialization
        maxKey = 0xFFFF;
        key = 0;
        for (std::size_t i = 0; i < whiteSamplesNum; ++i)
        {
            whiteSamples[i] = random_double() - 0.5;
        }

        for (std::size_t i = 0; i < samplesCount; ++i)
        {
            m_data[i] = m_amplitude * pink_sample();
        }
    }

    /**
     * Generates a single pink noise sample using Voss algorithm.
     *
     * @return pink noise sample
     */
    double pink_noise_generator::pink_sample()
    {
        int lastKey = key;
        double sum = 0;

        key++;
        if (key > maxKey)
            key = 0;

        int diff = lastKey ^ key;
        for (std::size_t i = 0; i < whiteSamplesNum; ++i)
        {
            if (diff & (1 << i))
                whiteSamples[i] = random_double() - 0.5;
            sum += whiteSamples[i];
        }

        return sum / whiteSamplesNum;
    }
}
