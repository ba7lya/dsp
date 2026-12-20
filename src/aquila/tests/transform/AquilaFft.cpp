// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "Fft.h"
#include "aquila/global.h"
#include "aquila/transform/AquilaFft.h"
#include "UnitTest++/UnitTest++.h"


SUITE(aquila_fft)
{
    TEST(Delta)
    {
        delta_spectrum_test<Aquila::aquila_fft, 8>();
        delta_spectrum_test<Aquila::aquila_fft, 16>();
        delta_spectrum_test<Aquila::aquila_fft, 128>();
        delta_spectrum_test<Aquila::aquila_fft, 1024>();
    }

    TEST(ConstSignal)
    {
        const_spectrum_test<Aquila::aquila_fft, 8>();
        const_spectrum_test<Aquila::aquila_fft, 16>();
        const_spectrum_test<Aquila::aquila_fft, 128>();
        const_spectrum_test<Aquila::aquila_fft, 1024>();
    }

    TEST(Identity)
    {
        identity_test<Aquila::aquila_fft, 8>();
        identity_test<Aquila::aquila_fft, 16>();
        identity_test<Aquila::aquila_fft, 128>();
        identity_test<Aquila::aquila_fft, 1024>();
    }
}
