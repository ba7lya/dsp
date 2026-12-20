// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <format>
#include <gtest/gtest.h>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <toml++/toml.hpp>
#include <tuple>
#include <utility>
#include <vector>

#include "common.hxx"
#include "features.hxx"
#include "test_config.hxx"

namespace {

struct owning_input {
    float samplerate_;
    std::vector<float> timedata_;
    std::vector<std::complex<float>> spectrum_;

    explicit operator ba7lya::dsp::feature_input() const {
        return {
            .samplerate_ = samplerate_,
            .timedata_ = timedata_,
            .spectrum_ = spectrum_,
            .fingerprint_ = {},
        };
    }
};

using parameter_map = std::map<std::string, double>;

// NOLINTNEXTLINE(bugprone-exception-escape) - fixture aggregate stores std::string.
struct test_case {
    std::string name_;
    owning_input input_;
    parameter_map parameters_;
    double result_;
};

struct feature_test_config {
    std::string feature_;
    std::vector<test_case> tests_;
};

class parse_error : public std::runtime_error {
    using runtime_error::runtime_error;
};

// NOLINTBEGIN(bugprone-unchecked-optional-access)

template<typename T, typename TomlType = T>
std::vector<T> parse_array(const toml::node& node) {
    if (const auto* arr = node.as_array()) {
        std::vector<T> vec(arr->size());
        std::transform(arr->begin(), arr->end(), vec.begin(), [](const toml::node& v) {
            return v.value<TomlType>().value();
        });
        return vec;
    }
    throw parse_error("node is not an array");
}

owning_input parse_input(const toml::node& node) {
    if (const auto* tbl = node.as_table()) {
        return owning_input {
            .samplerate_ = tbl->at_path("samplerate").value_or(0.0F),
            .timedata_ = tbl->contains("timedata") ? parse_array<float>(tbl->at("timedata"))
                                                   : std::vector<float> {},
            .spectrum_ = tbl->contains("spectrum")
                           ? parse_array<std::complex<float>, float>(tbl->at("spectrum"))
                           : std::vector<std::complex<float>> {},
        };
    }
    throw parse_error("input is not a table");
}

parameter_map parse_parameters(const toml::node& node) {
    if (const auto* tbl = node.as_table()) {
        parameter_map params;
        for (const auto& [key, value] : *tbl) {
            params.emplace(key.str(), value.value<double>().value());
        }
        return params;
    }
    throw parse_error("params is not a table");
}

test_case parse_test_case(const toml::node& node) {
    if (const toml::table* tbl = node.as_table()) {
        return test_case {
            .name_ = tbl->at("name").value<std::string>().value(),
            .input_ = parse_input(tbl->at("input")),
            .parameters_
            = tbl->contains("params") ? parse_parameters(tbl->at("params")) : parameter_map {},
            .result_ = tbl->at("result").value<double>().value(),
        };
    }
    throw parse_error("test is not an object");
}

std::vector<test_case> parse_test_cases(const toml::node& node) {
    std::vector<test_case> tests;
    if (const toml::array* arr = node.as_array()) {
        for (const auto& test : *arr) { tests.push_back(parse_test_case(test)); }
    }
    return tests;
}

feature_test_config parse_test_config(const std::filesystem::path& path) {
    const toml::table tbl = toml::parse_file(path.c_str());
    return feature_test_config {
        .feature_ = tbl.at("feature").value<std::string>().value(),
        .tests_ = parse_test_cases(tbl.at("tests")),
    };
}

// NOLINTEND(bugprone-unchecked-optional-access)

template<typename Tuple, typename F>
constexpr void for_each(Tuple&& tuple, F f) {
    std::apply(
        [&f](auto&&... args) { (std::invoke(f, std::forward<decltype(args)>(args)), ...); },
        std::forward<Tuple>(tuple)
    );
}

template<typename R, typename... Args>
R compute_feature(
    R (*func)(const ba7lya::dsp::environment&, ba7lya::dsp::feature_input, Args...),
    ba7lya::dsp::feature_input input,
    const std::array<std::string, sizeof...(Args)>& param_names,
    const parameter_map& param_values
) {
    const ba7lya::dsp::environment env {};
    std::tuple<Args...> args; // NOLINT(*const-correctness), false positive
    for_each(args, [&, index = size_t { 0 }]<typename Arg>(Arg& arg) mutable {
        const auto& param_name = param_names.at(index++);
        if (not param_values.contains(param_name)) {
            throw std::runtime_error(std::format("Parameter not found: {}", param_name));
        }
        arg = static_cast<Arg>(param_values.at(param_name));
    });

    return std::apply(
        [&](auto&&... args_unpacked) {
            return func(env, input, std::forward<decltype(args_unpacked)>(args_unpacked)...);
        },
        args
    );
}

template<typename Intermediate, typename T>
constexpr T cast_error(T value) {
    return std::abs(value - static_cast<T>(static_cast<Intermediate>(value)));
}

template<typename R, typename... Args>
// NOLINTNEXTLINE(readability-function-cognitive-complexity) - NaN/Inf branches.
void run_tests(
    std::string_view test_config_filename,
    R (*func)(const ba7lya::dsp::environment&, ba7lya::dsp::feature_input, Args...),
    const std::array<std::string, sizeof...(Args)>& param_names
) {
    const auto test_config = parse_test_config(
        std::filesystem::path { ba7lya::dsp::test::test_dir } / test_config_filename
    );
    for (const auto& test : test_config.tests_) {
        SCOPED_TRACE(test.name_);

        ASSERT_EQ(test.parameters_.size(), param_names.size());

        const auto result = compute_feature(
            func,
            static_cast<ba7lya::dsp::feature_input>(test.input_),
            param_names,
            test.parameters_
        );

        if (std::isnan(test.result_)) { EXPECT_TRUE(std::isnan(result)); }
        else if (std::isinf(test.result_)) { EXPECT_TRUE(std::isinf(result)); }
        else {
            const auto abs_tol = static_cast<double>(cast_error<float>(test.result_));
            const auto rel_tol
                = 1e-6 * std::max(std::abs(test.result_), std::abs(static_cast<double>(result)));
            EXPECT_NEAR(static_cast<double>(result), test.result_, std::max(abs_tol, rel_tol));
        }
    }
}

} // namespace

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TEST_FEATURE(test_name, config_name, func) \
    TEST(features, test_name) { run_tests("test_features_" config_name ".toml", func, {}); }

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TEST_FEATURE_ARGS(test_name, config_name, func, ...)                    \
    TEST(features, test_name) {                                                 \
        run_tests("test_features_" config_name ".toml", func, { __VA_ARGS__ }); \
    }

TEST_FEATURE(clearance_factor, "clearance-factor", ba7lya::dsp::clearance_factor)
TEST_FEATURE(crest_factor, "crest-factor", ba7lya::dsp::crest_factor)
TEST_FEATURE(energy, "energy", ba7lya::dsp::energy)
TEST_FEATURE(impulse_factor, "impulse-factor", ba7lya::dsp::impulse_factor)
TEST_FEATURE(kurtosis, "kurtosis", ba7lya::dsp::kurtosis)
TEST_FEATURE_ARGS(partial_power, "partial-power", ba7lya::dsp::partial_power, "fmin", "fmax")
TEST_FEATURE(peak_amplitude, "peak-amplitude", ba7lya::dsp::peak_amplitude)
TEST_FEATURE(rms, "rms", ba7lya::dsp::rms)
TEST_FEATURE(shape_factor, "shape-factor", ba7lya::dsp::shape_factor)
TEST_FEATURE(skewness, "skewness", ba7lya::dsp::skewness)
TEST_FEATURE(spectral_centroid, "spectral-centroid", ba7lya::dsp::spectral_centroid)
TEST_FEATURE(spectral_entropy, "spectral-entropy", ba7lya::dsp::spectral_entropy)
TEST_FEATURE(spectral_flatness, "spectral-flatness", ba7lya::dsp::spectral_flatness)
TEST_FEATURE(spectral_kurtosis, "spectral-kurtosis", ba7lya::dsp::spectral_kurtosis)
TEST_FEATURE(
    spectral_peak_frequency,
    "spectral-peak-frequency",
    ba7lya::dsp::spectral_peak_frequency
)
TEST_FEATURE_ARGS(spectral_rolloff, "spectral-rolloff", ba7lya::dsp::spectral_rolloff, "rolloff")
TEST_FEATURE(spectral_skewness, "spectral-skewness", ba7lya::dsp::spectral_skewness)
TEST_FEATURE(spectral_variance, "spectral-variance", ba7lya::dsp::spectral_variance)
TEST_FEATURE(zero_crossing_rate, "zero-crossing-rate", ba7lya::dsp::zero_crossing_rate)

TEST(features, rejects_non_table_input) {
    const toml::table tbl = toml::parse("input = [1, 2]\n");
    EXPECT_THROW(parse_input(tbl.at("input")), parse_error);
}

TEST(features, rejects_non_table_parameters) {
    const toml::table tbl = toml::parse("params = [1, 2]\n");
    EXPECT_THROW(parse_parameters(tbl.at("params")), parse_error);
}

TEST(features, rejects_non_array_sample_series) {
    const toml::table tbl = toml::parse("input = { timedata = 1 }\n");
    EXPECT_THROW(parse_input(tbl.at("input")), parse_error);
}
