// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * Playing the Imperial March from Star Wars.
 *
 * Notes and timings found at:
 *    http://processors.wiki.ti.com/index.php/Playing_The_Imperial_March
 */

#include "aquila/synth/SineSynthesizer.h"
#include <iostream>

int main(int argc, char** argv)
{
    std::cout << " The Imperial March (Darth Vader's Theme) \n\n"
                 " composed by John Williams \n"
                 " played by SFML, Aquila and... your speakers! \n\n"
                 " Aquila DSP library: \n"
                 " \t http://aquila-dsp.org \n\n"
                 " SFML multimedia library: \n"
                 " \t http://www.sfml-dev.org \n\n"
                 " Notes and timings found at: \n"
                 " \t http://processors.wiki.ti.com/index.php/Playing_The_Imperial_March \n\n"
                 " (c) Zbigniew Siciarz 2010 \n" << std::endl;

    const Aquila::FrequencyType SAMPLE_FREQUENCY = 44100;
    Aquila::sine_synthesizer synth(SAMPLE_FREQUENCY);

    synth.play_note("A4", 500);
    synth.play_note("A4", 500);
    synth.play_note("A4", 500);
    synth.play_note("F4", 350);
    synth.play_note("C5", 150);
    synth.play_note("A4", 500);
    synth.play_note("F4", 350);
    synth.play_note("C5", 150);
    synth.play_note("A4", 650);

    synth.play_note("pause", 150);

    synth.play_note("E5", 500);
    synth.play_note("E5", 500);
    synth.play_note("E5", 500);
    synth.play_note("F5", 350);
    synth.play_note("C5", 150);
    synth.play_note("G4S", 500);
    synth.play_note("F4", 350);
    synth.play_note("C5", 150);
    synth.play_note("A4", 650);

    synth.play_note("pause", 150);

    synth.play_note("A5", 500);
    synth.play_note("A4", 300);
    synth.play_note("A4", 150);
    synth.play_note("A5", 400);
    synth.play_note("G5S", 200);
    synth.play_note("G5", 200);
    synth.play_note("F5S", 125);
    synth.play_note("F5", 125);
    synth.play_note("F5S", 250);

    synth.play_note("pause", 250);

    synth.play_note("A4S", 250);
    synth.play_note("D5S", 400);
    synth.play_note("D5", 200);
    synth.play_note("C5S", 200);
    synth.play_note("C5", 125);
    synth.play_note("B4", 125);
    synth.play_note("C5", 250);

    synth.play_note("pause", 250);

    synth.play_note("F4", 125);
    synth.play_note("G4S", 500);
    synth.play_note("F4", 375);
    synth.play_note("A4", 125);
    synth.play_note("C5", 500);
    synth.play_note("A4", 375);
    synth.play_note("C5", 125);
    synth.play_note("E5", 650);

    synth.play_note("A5", 500);
    synth.play_note("A4", 300);
    synth.play_note("A4", 150);
    synth.play_note("A5", 400);
    synth.play_note("G5S", 200);
    synth.play_note("G5", 200);
    synth.play_note("F5S", 125);
    synth.play_note("F5", 125);
    synth.play_note("F5S", 250);

    synth.play_note("pause", 250);

    synth.play_note("A4S", 250);
    synth.play_note("D5S", 400);
    synth.play_note("D5", 200);
    synth.play_note("C5S", 200);
    synth.play_note("C5", 125);
    synth.play_note("B4", 125);
    synth.play_note("C5", 250);

    synth.play_note("pause", 250);

    synth.play_note("F4", 250);
    synth.play_note("G4S", 500);
    synth.play_note("F4", 375);
    synth.play_note("C5", 125);
    synth.play_note("A4", 500);
    synth.play_note("F4", 375);
    synth.play_note("C5", 125);
    synth.play_note("A4", 650);

    return 0;
}
