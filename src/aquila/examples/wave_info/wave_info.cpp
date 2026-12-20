// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/WaveFile.h"
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: wave_info <FILENAME>" << std::endl;
        return 1;
    }
    Aquila::wave_file wav(argv[1]);
    std::cout << "Filename: "           << wav.get_filename();
    std::cout << "\nLength: "           << wav.get_audio_length()     << " ms";
    std::cout << "\nSample frequency: " << wav.get_sample_frequency() << " Hz";
    std::cout << "\nChannels: "         << wav.get_channels_num();
    std::cout << "\nByte rate: "        << wav.get_bytes_per_sec()/1024 << " kB/s";
    std::cout << "\nBits per sample: "  << wav.get_bits_per_sample() << "b\n";

    return 0;
}
