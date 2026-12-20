// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file SoundBufferAdapter.cpp
 *
 * A wrapper around SignalSource to use as a sound buffer in SFML.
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

#include "SoundBufferAdapter.h"
#include "../source/SignalSource.h"
#include <SFML/System.hpp>
#include <algorithm>

namespace Aquila
{
    /**
     * Creates the buffer with no initial data.
     */
    sound_buffer_adapter::sound_buffer_adapter():
        SoundBuffer()
    {
    }

    /**
     * Copy constructor.
     *
     * @param other buffer instance to copy from
     */
    sound_buffer_adapter::sound_buffer_adapter(const sound_buffer_adapter &other):
        SoundBuffer(other)
    {
    }

    /**
     * Creates the buffer with initial data provided by signal source.
     *
     * @param source signal source
     */
    sound_buffer_adapter::sound_buffer_adapter(const signal_source &source):
        SoundBuffer()
    {
        load_from_signal_source(source);
    }

    /**
     * Destructor - does nothing by itself.
     *
     * Relies on virtual call to the destructor of the parent class.
     */
    sound_buffer_adapter::~sound_buffer_adapter()
    {
    }

    /**
     * Loads sound data from an instance of SignalSource-subclass.
     *
     * Data read from source are converted to SFML-compatible sample array
     * and loaded into the buffer.
     *
     * Name capitalized for consistency with SFML coding style.
     *
     * @todo get rid of copying data around, let's come up with some better way
     *
     * @param source signal source
     * @return true if successfully loaded
     */
    bool sound_buffer_adapter::load_from_signal_source(const signal_source &source)
    {
        sf::Int16* samples = new sf::Int16[source.get_samples_count()];
        std::copy(source.begin(), source.end(), samples);
        bool result = loadFromSamples(samples,
                                     source.get_samples_count(),
                                     1,
                                     static_cast<unsigned int>(source.get_sample_frequency()));
        delete [] samples;

        return result;
    }
}
