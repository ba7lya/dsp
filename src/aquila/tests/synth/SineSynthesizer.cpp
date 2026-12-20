// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/synth/SineSynthesizer.h"
#include "UnitTest++/UnitTest++.h"


SUITE(sine_synthesizer)
{
    TEST(PlayNote)
    {
        Aquila::sine_synthesizer synthesizer(44100);
        synthesizer.play_note("A4", 100);
    }

    TEST(PlayUnknownNote)
    {
        Aquila::sine_synthesizer synthesizer(44100);
        synthesizer.play_note("XX", 100);
    }
}
