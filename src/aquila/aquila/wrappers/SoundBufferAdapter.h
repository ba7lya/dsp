// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file SoundBufferAdapter.h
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

#ifndef SOUNDBUFFERADAPTER_H
#define SOUNDBUFFERADAPTER_H

#include "../global.h"
#include <SFML/Audio.hpp>

namespace Aquila
{
    class signal_source;

    /**
     * A wrapper around SignalSource to use as a sound buffer in SFML.
     */
    class AQUILA_EXPORT sound_buffer_adapter : public sf::SoundBuffer
    {
    public:
        sound_buffer_adapter();
        sound_buffer_adapter(const sound_buffer_adapter& other);
        sound_buffer_adapter(const signal_source& source);
        ~sound_buffer_adapter();

        bool load_from_signal_source(const signal_source& source);
    };
}

#endif // SOUNDBUFFERADAPTER_H
