// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <gtest/gtest.h>
#include <span>
#include <vector>

#include "common.hxx"
#include "features.hxx"
#include "hash.hxx"

TEST(hash, environment_hash_is_zero) {
    const ba7lya::dsp::environment env {};
    EXPECT_EQ(ba7lya::dsp::hash_value(env), 0U);
}

TEST(hash, span_hash_depends_on_content) {
    const std::vector<float> first { 1.0F, 2.0F, 3.0F };
    const std::vector<float> second { 1.0F, 2.0F, 4.0F };
    const std::span<const float> first_span { first };
    const std::span<const float> second_span { second };

    EXPECT_EQ(
        ba7lya::dsp::hash_value(first_span),
        ba7lya::dsp::hash_value(std::span<const float> { first })
    );
    EXPECT_NE(ba7lya::dsp::hash_value(first_span), ba7lya::dsp::hash_value(second_span));
}

TEST(hash, feature_input_uses_fingerprint_when_present) {
    const std::vector<float> timedata { 1.0F, -1.0F };
    const ba7lya::dsp::feature_input input {
        .samplerate_ = 1.0F,
        .timedata_ = timedata,
        .spectrum_ = {},
        .fingerprint_ = 42U,
    };

    EXPECT_EQ(ba7lya::dsp::hash_value(input), 42U);
}

TEST(hash, feature_input_equal_data_has_equal_hash) {
    const std::vector<float> timedata { 1.0F, -1.0F, 0.5F };
    const ba7lya::dsp::feature_input first {
        .samplerate_ = 10.0F,
        .timedata_ = timedata,
        .spectrum_ = {},
        .fingerprint_ = {},
    };
    const ba7lya::dsp::feature_input second {
        .samplerate_ = 10.0F,
        .timedata_ = timedata,
        .spectrum_ = {},
        .fingerprint_ = {},
    };

    EXPECT_EQ(ba7lya::dsp::hash_value(first), ba7lya::dsp::hash_value(second));
}
