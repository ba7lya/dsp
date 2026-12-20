// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * Plucked string synthesis using Karplus-Strong algorithm.
 *
 */

#include "aquila/synth/KarplusStrongSynthesizer.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


class note_reader
{
public:
    note_reader(Aquila::synthesizer& synthesizer):
        m_synthesizer(synthesizer)
    {
    }

    void play_string(const std::string& notes)
    {
        std::istringstream stream(notes);
        play_stream(stream);
    }

    void play_file(const std::string& filename)
    {
        std::ifstream stream(filename);
        play_stream(stream);
    }

    void play_stream(std::istream& stream)
    {
        std::string line, note;
        unsigned int duration, lineNumber = 0;
        while(std::getline(stream, line))
        {
            lineNumber++;
            if (!line.empty())
            {
                std::istringstream lineStream(line);
                if (lineStream >> note >> duration)
                {
                    m_synthesizer.play_note(note, duration);
                }
                else
                {
                    std::cerr << "Parse error on line " << lineNumber
                              << ": '" << line << "'" << std::endl;
                }
            }
        }
    }

private:
    Aquila::synthesizer& m_synthesizer;
};

const std::string Cmajor =
    "C4 500\n"
    "D4 500\n"
    "E4 500\n"
    "F4 500\n"
    "G4 500\n"
    "A4 500\n"
    "B4 500\n"
    "C5 500\n"
    "pause 500\n"
    "C5 500\n"
    "B4 500\n"
    "A4 500\n"
    "G4 500\n"
    "F4 500\n"
    "E4 500\n"
    "D4 500\n"
    "C4 500\n";

int main(int argc, char** argv)
{
    std::cout << "Plucked string synthesis using Karplus-Strong algorithm\n";
    const Aquila::FrequencyType SAMPLE_FREQUENCY = 44100;
    Aquila::karplus_strong_synthesizer synth(SAMPLE_FREQUENCY);
    note_reader reader(synth);
    if (argc < 2)
    {
        std::cout << "No filename provided, playing C major scale" << std::endl;
        reader.play_string(Cmajor);
    }
    else
    {
        std::cout << "Playing notes from " << argv[1] << std::endl;
        reader.play_file(argv[1]);
    }

    return 0;
}
