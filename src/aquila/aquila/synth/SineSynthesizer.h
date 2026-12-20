// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file SineSynthesizer.h
 *
 * Simple sine tone synthesis.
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

#ifndef SINESYNTHESIZER_H
#define SINESYNTHESIZER_H

#include "../global.h"
#include "Synthesizer.h"
#include "../source/generator/SineGenerator.h"

namespace Aquila
{
    /**
     * Sine wave synthesizer.
     */
    class AQUILA_EXPORT sine_synthesizer : public synthesizer
    {
    public:
        /**
         * Creates the synthesizer object.
         *
         * @param sampleFrequency sample frequency of the audio signal
         */
        sine_synthesizer(FrequencyType sampleFrequency):
            synthesizer(sampleFrequency), m_generator(sampleFrequency)
        {
            m_generator.set_amplitude(8192);
        }

    protected:
        void play_frequency(FrequencyType note, unsigned int duration);

    private:
        /**
         * Underlying sine generator.
         */
        sine_generator m_generator;
    };
}

#endif // SINESYNTHESIZER_H
