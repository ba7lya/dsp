// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "Fft.h"
#include "aquila/global.h"
#include "aquila/transform/Dft.h"
#include "UnitTest++/UnitTest++.h"


SUITE(dft)
{
    TEST(Delta)
    {
        delta_spectrum_test<Aquila::dft, 8>();
        delta_spectrum_test<Aquila::dft, 16>();
        delta_spectrum_test<Aquila::dft, 128>();
        delta_spectrum_test<Aquila::dft, 1024>();
    }

    TEST(ConstSignal)
    {
        const_spectrum_test<Aquila::dft, 8>();
        const_spectrum_test<Aquila::dft, 16>();
        const_spectrum_test<Aquila::dft, 128>();
        const_spectrum_test<Aquila::dft, 1024>();
    }

    TEST(DeltaInverse)
    {
        delta_inverse_test<Aquila::dft, 8>();
        delta_inverse_test<Aquila::dft, 16>();
        delta_inverse_test<Aquila::dft, 128>();
        delta_inverse_test<Aquila::dft, 1024>();
    }

    TEST(ConstInverse)
    {
        const_inverse_test<Aquila::dft, 8>();
        const_inverse_test<Aquila::dft, 16>();
        const_inverse_test<Aquila::dft, 128>();
        const_inverse_test<Aquila::dft, 1024>();
    }

    TEST(Identity)
    {
        identity_test<Aquila::dft, 8>();
        identity_test<Aquila::dft, 16>();
        identity_test<Aquila::dft, 128>();
        identity_test<Aquila::dft, 1024>();
    }
}
