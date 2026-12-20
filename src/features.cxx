// SPDX-License-Identifier: GPL-3.0-or-later

///
/// @file features.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-19
/// @copyright Copyright (c) 2026
///

#include "features.hxx"

#include <algorithm>
#include <cassert>
#include <cmath> // round
#include <complex>
#include <concepts>
#include <cstddef> // size_t
#include <iterator>
#include <limits>
#include <numeric> // reduce
#include <ranges>
#include <vector>

#include "common.hxx"

namespace {

template<std::floating_point T>
constexpr T quite_nan() noexcept {
    static_assert(std::numeric_limits<T>::has_quiet_NaN);
    return std::numeric_limits<T>::quiet_NaN();
}

///
/// @brief Integral-valued powers
/// @see https://en.wikipedia.org/wiki/Exponentiation_by_squaring
/// @see https://github.com/kthohr/gcem/blob/master/include%2Fgcem_incl%2Fpow_integral.hpp
///
template<size_t Exp, typename T>
constexpr T pow(T base) noexcept {
    if constexpr (Exp == 0) { return T { 1 }; }
    else if constexpr (Exp % 2 == 0) { return pow<Exp / 2>(base) * pow<Exp / 2>(base); }
    else { return base * pow<Exp - 1>(base); }
}

template<typename T, std::ranges::input_range Range>
constexpr T sum(const Range& range) {
    return std::reduce(std::ranges::begin(range), std::ranges::end(range), T { 0 });
}

template<std::floating_point T, std::ranges::input_range Range>
constexpr T mean(const Range& range) {
    return sum<T>(range) / std::ranges::size(range);
}

template<std::floating_point T, std::ranges::input_range Range>
constexpr T geometric_mean(const Range& range) {
    T log_sum { 0 };
    for (const auto& value : range) {
        if (value == 0) { return T { 0 }; }
        log_sum += std::log(value);
    }
    return std::exp(log_sum / std::ranges::size(range));
}

template<std::ranges::input_range Range>
constexpr auto max_element(const Range& range) {
    // with optimized version for views (lazy evaluation)
    if constexpr (std::ranges::view<Range>) {
        if (range.empty()) { return range.end(); }
        auto it = range.begin();
        auto largest = range.begin();
        auto largest_value = *largest; // cache largest value to avoid recomputation in lazy views
        while (++it != range.end()) {
            if (*it > largest_value) {
                largest = it;
                largest_value = *it;
            }
        }
        return largest;
    }
    else { return std::ranges::max_element(range); }
}

constexpr float bin_to_hz(float samplerate, std::integral auto bins, auto bin) noexcept {
    if (bins <= 1) { return quite_nan<float>(); }
    // TODO: handle unexpected arguments
    // assert(static_cast<float>(bin) <= static_cast<float>(bins - 1));
    return 0.5F * samplerate * static_cast<float>(bin) / static_cast<float>(bins - 1);
}

constexpr size_t hz_to_bin(
    float samplerate,
    std::integral auto bins,
    float frequency,
    float (*rounding_func)(float) = std::round
) noexcept {
    if (samplerate == 0.0F || bins <= 1) { return 0; }
    // TODO: handle unexpected arguments
    assert(frequency >= 0.0F);
    assert(frequency <= 0.5F * samplerate);
    const auto bin = static_cast<float>(bins - 1) * frequency / (0.5F * samplerate);
    return static_cast<size_t>(rounding_func(bin));
}

template<std::ranges::input_range Range>
constexpr auto square_view(const Range& range) {
    return std::views::transform(range, [](auto v) { return v * v; });
}

template<std::ranges::input_range Range>
constexpr auto abs_view(const Range& range) {
    return std::views::transform(range, [](auto v) { return std::abs(v); });
}

template<std::ranges::input_range Range>
constexpr auto sqrt_view(const Range& range) {
    return std::views::transform(range, [](auto v) { return std::sqrt(v); });
}

} // namespace

namespace ba7lya::dsp {

using timedata_view = decltype(feature_input::timedata_);
using spectrum_view = decltype(feature_input::spectrum_);

inline static std::pmr::memory_resource* mem_resource_or_default(environment& env) noexcept {
    return env.mem_resource_ != nullptr ? env.mem_resource_ : std::pmr::get_default_resource();
}

/* -------------------------------------------- Basic ------------------------------------------- */

float peak_amplitude([[maybe_unused]] environment& env, feature_input input) {
    if (input.timedata_.empty()) { return 0.0F; }
    const auto [min, max] = std::ranges::minmax(input.timedata_);
    return std::max(std::abs(min), std::abs(max));
}

float energy([[maybe_unused]] environment& env, feature_input input) {
    return sum<float>(square_view(input.timedata_)) / input.samplerate_;
}

float rms([[maybe_unused]] environment& env, feature_input input) {
    return std::sqrt(mean<float>(square_view(input.timedata_)));
}

float crest_factor([[maybe_unused]] environment& env, feature_input input) {
    return peak_amplitude(env, input) / rms(env, input);
}

float impulse_factor([[maybe_unused]] environment& env, feature_input input) {
    return peak_amplitude(env, input) / mean<float>(abs_view(input.timedata_));
}

float clearance_factor([[maybe_unused]] environment& env, feature_input input) {
    return peak_amplitude(env, input) / pow<2>(mean<float>(sqrt_view(abs_view(input.timedata_))));
}

float shape_factor([[maybe_unused]] environment& env, feature_input input) {
    return rms(env, input) / mean<float>(abs_view(input.timedata_));
}

static size_t zero_crossings(timedata_view y) {
    const auto is_positive = [](auto v) { return v >= 0; };
    size_t crossings = 0;
    for (size_t i = 1; i < y.size(); ++i) {
        if (is_positive(y[i - 1]) != is_positive(y[i])) { ++crossings; }
    }
    return crossings;
}

float zero_crossing_rate([[maybe_unused]] environment& env, feature_input input) {
    const auto to_rate = input.samplerate_ / static_cast<float>(input.timedata_.size());
    return to_rate * static_cast<float>(zero_crossings(input.timedata_));
}

/* ----------------------------------------- Statistics ----------------------------------------- */

template<size_t N>
static constexpr float central_moment(timedata_view y, float y_mean) {
    return mean<float>(std::views::transform(y, [y_mean](auto v) { return pow<N>(v - y_mean); }));
}

template<size_t N>
static constexpr float standardized_moment(timedata_view y) {
    if (y.size() < N) { return quite_nan<float>(); }
    const auto y_mean = mean<float>(y);
    return central_moment<N>(y, y_mean) / pow<N>(std::sqrt(central_moment<2>(y, y_mean)));
}

float skewness([[maybe_unused]] environment& env, feature_input input) {
    return standardized_moment<3>(input.timedata_);
}

float kurtosis([[maybe_unused]] environment& env, feature_input input) {
    return standardized_moment<4>(input.timedata_);
}

/* ------------------------------------------ Spectral ------------------------------------------ */

[[maybe_unused]]
static std::pmr::vector<float> power_spectrum_allocate(environment& env, feature_input input) {
    const auto bins = input.spectrum_.size();
    std::pmr::vector<float> power_spectrum(bins, mem_resource_or_default(env));
    std::transform(
        input.spectrum_.begin(),
        input.spectrum_.end(),
        power_spectrum.begin(),
        [](std::complex<float> c) { return std::norm(c); }
    );
    return power_spectrum;
}

static constexpr auto power_spectrum_view(spectrum_view spectrum) {
    return std::views::transform(spectrum, [](auto c) { return std::norm(c); });
}

float partial_power(
    [[maybe_unused]] environment& env,
    feature_input input,
    float fmin,
    float fmax
) {
    fmin = std::clamp(fmin, 0.0F, 0.5F * input.samplerate_);
    fmax = std::clamp(fmax, fmin, 0.5F * input.samplerate_);
    const auto ps = power_spectrum_view(input.spectrum_);
    const auto ps_range = std::ranges::subrange(
        // NOLINTBEGIN(*narrowing-conversions)
        ps.begin() + hz_to_bin(input.samplerate_, ps.size(), fmin, std::floor),
        ps.begin() + hz_to_bin(input.samplerate_, ps.size(), fmax, std::floor)
        // NOLINTEND(*narrowing-conversions)
    );
    return sum<float>(ps_range) / sum<float>(ps);
}

float spectral_peak_frequency([[maybe_unused]] environment& env, feature_input input) {
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    const auto it = max_element(power_spectrum);
    if (it == power_spectrum.end()) { return quite_nan<float>(); }
    const auto bin = std::distance(power_spectrum.begin(), it);
    return bin_to_hz(input.samplerate_, power_spectrum.size(), bin);
}

float spectral_centroid([[maybe_unused]] environment& env, feature_input input) {
    // TODO: workaround to prevent bin = 0 / 0, which returns NOT NaN with MSVC
    if (input.spectrum_.empty()) { return quite_nan<float>(); }
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    const auto bins = power_spectrum.size();
    float power_sum = 0.0F;
    float power_sum_weighted = 0.0F;
    for (size_t bin = 0; bin < bins; ++bin) {
        const auto power = power_spectrum[static_cast<std::ptrdiff_t>(bin)];
        power_sum += power;
        power_sum_weighted += power * static_cast<float>(bin);
    }
    return bin_to_hz(input.samplerate_, bins, power_sum_weighted / power_sum);
}

template<size_t N>
static float spectral_central_moment(
    [[maybe_unused]] environment& env,
    feature_input input,
    float f_centroid
) {
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    const auto bins = power_spectrum.size();
    const auto factor_bin_to_hz = bin_to_hz(input.samplerate_, bins, 1);
    float power_sum = 0.0F;
    float power_sum_weighted = 0.0F;
    for (size_t bin = 0; bin < bins; ++bin) {
        const auto power = power_spectrum[static_cast<std::ptrdiff_t>(bin)];
        const auto f = factor_bin_to_hz * static_cast<float>(bin);
        power_sum += power;
        power_sum_weighted += power * pow<N>(f - f_centroid);
    }
    return power_sum_weighted / power_sum;
}

template<size_t N>
static float spectral_standardized_moment([[maybe_unused]] environment& env, feature_input input) {
    const auto f_centroid = spectral_centroid(env, input);
    return spectral_central_moment<N>(env, input, f_centroid)
         / pow<N>(std::sqrt(spectral_central_moment<2>(env, input, f_centroid)));
}

float spectral_variance(environment& env, feature_input input) {
    return spectral_central_moment<2>(env, input, spectral_centroid(env, input));
}

float spectral_skewness(environment& env, feature_input input) {
    return spectral_standardized_moment<3>(env, input);
}

float spectral_kurtosis(environment& env, feature_input input) {
    return spectral_standardized_moment<4>(env, input);
}

float spectral_rolloff(environment& env, feature_input input, float rolloff) {
    if (input.spectrum_.empty()) { return 0.0F; }
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    std::pmr::vector<float> acc(power_spectrum.size(), mem_resource_or_default(env));
    std::partial_sum(power_spectrum.begin(), power_spectrum.end(), acc.begin());

    const auto total = acc.back();
    const auto threshold = total * std::clamp(rolloff, 0.0F, 1.0F);

    const auto it = std::upper_bound(acc.begin(), acc.end(), threshold);
    const auto bin = std::distance(acc.begin(), it);
    return bin_to_hz(input.samplerate_, input.spectrum_.size(), bin);
}

float spectral_entropy([[maybe_unused]] environment& env, feature_input input) {
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    float power_sum = 0.0F;
    float power_sum_weighted = 0.0F;
    for (const auto power : power_spectrum) {
        power_sum += power;
        if (power > 0.0F) { power_sum_weighted += power * std::log2(power); }
    }
    if (power_sum == 0.0F || power_spectrum.size() <= 1) { return 0.0F; }
    const auto entropy = std::log2(power_sum) - (power_sum_weighted / power_sum);
    return entropy / std::log2(static_cast<float>(power_spectrum.size()));
}

float spectral_flatness([[maybe_unused]] environment& env, feature_input input) {
    const auto power_spectrum = power_spectrum_view(input.spectrum_);
    return geometric_mean<float>(power_spectrum) / mean<float>(power_spectrum);
}

} // namespace ba7lya::dsp
