// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file WaveFileHandler.h
 *
 * A utility class to handle loading and saving of .wav files.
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

#ifndef WAVEFILEHANDLER_H
#define WAVEFILEHANDLER_H

#include "../global.h"
#include "SignalSource.h"
#include "WaveFile.h"
#include <cstddef>
#include <string>

namespace Aquila
{
    /**
     * Forward declaration to avoid including WaveFile.h header.
     */
    struct wave_header;

    /**
     * A utility class to handle loading and saving of .wav files.
     */
    class AQUILA_EXPORT wave_file_handler
    {
    public:
        wave_file_handler(const std::string& filename);

        void read_header_and_channels(wave_header& header,
            wave_file::ChannelType& leftChannel, wave_file::ChannelType& rightChannel);

        void save(const signal_source& source);

        static void decode16bit(wave_file::ChannelType& channel,
            short* data, std::size_t channelSize);
        static void decode16bit_stereo(wave_file::ChannelType& leftChannel,
            wave_file::ChannelType& rightChannel, short* data, std::size_t channelSize);

        static void decode8bit(wave_file::ChannelType& channel,
            short* data, std::size_t channelSize);
        static void decode8bit_stereo(wave_file::ChannelType& leftChannel,
            wave_file::ChannelType& rightChannel, short* data, std::size_t channelSize);

        static void encode16bit(const signal_source& source, short* data, std::size_t dataSize);
        static void encode8bit(const signal_source& source, short* data, std::size_t dataSize);

    private:
        void create_header(const signal_source& source, wave_header& header);
        static void split_bytes(short twoBytes, unsigned char& lb, unsigned char& hb);

        /**
         * Destination or source file.
         */
        std::string m_filename;
    };
}

#endif // WAVEFILEHANDLER_H
