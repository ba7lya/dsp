// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <cmath>
#include <gtest/gtest.h>

#include "common.hxx"
#include "features.hxx"

namespace {

ba7lya::dsp::feature_input empty_input() {
    return ba7lya::dsp::feature_input {
        .samplerate_ = 1.0F,
        .timedata_ = {},
        .spectrum_ = {},
        .fingerprint_ = {},
    };
}

} // namespace

TEST(feature_edges, peak_amplitude_of_empty_signal_is_zero) {
    const ba7lya::dsp::environment env {};
    EXPECT_EQ(ba7lya::dsp::peak_amplitude(env, empty_input()), 0.0F);
}

TEST(feature_edges, spectral_centroid_of_empty_spectrum_is_nan) {
    const ba7lya::dsp::environment env {};
    EXPECT_TRUE(std::isnan(ba7lya::dsp::spectral_centroid(env, empty_input())));
}

TEST(feature_edges, spectral_rolloff_of_empty_spectrum_is_zero) {
    const ba7lya::dsp::environment env {};
    EXPECT_EQ(ba7lya::dsp::spectral_rolloff(env, empty_input(), 0.9F), 0.0F);
}
