// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "test_config.hxx"

#include <gtest/gtest.h>
#include <string>

#include "config.hxx"

TEST(config_header, matches_project_version) {
    EXPECT_EQ(std::string { DSP_VERSION }, std::string { ba7lya::dsp::test::version });
}

TEST(config_header, exposes_numeric_version_components) {
    EXPECT_EQ(DSP_VERSION_MAJOR, ba7lya::dsp::test::version_major);
    EXPECT_EQ(DSP_VERSION_MINOR, ba7lya::dsp::test::version_minor);
    EXPECT_EQ(DSP_VERSION_PATCH, ba7lya::dsp::test::version_patch);
}

TEST(config_header, contains_no_unresolved_placeholders) {
    EXPECT_EQ(std::string { DSP_VERSION }.find('@'), std::string::npos);
}
