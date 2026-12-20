// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/synth/KarplusStrongSynthesizer.h"
#include "UnitTest++/UnitTest++.h"


SUITE(karplus_strong_synthesizer)
{
    TEST(PlayNote)
    {
        Aquila::karplus_strong_synthesizer synthesizer(44100);
        synthesizer.play_note("A4", 100);
    }

    TEST(PlayUnknownNote)
    {
        Aquila::karplus_strong_synthesizer synthesizer(44100);
        synthesizer.play_note("XX", 100);
    }
}
