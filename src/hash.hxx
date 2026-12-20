// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file hash.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>

#define XXH_INLINE_ALL
#include <xxhash.h>

#include "common.hxx"
#include "features.hxx"

namespace ba7lya::dsp {

inline constexpr std::uint64_t hash_mix_constant = 0x9e3779b9ULL;

// https://www.boost.org/doc/libs/1_87_0/libs/container_hash/doc/html/hash.html#notes_hash_combine
inline void hash_mix(std::size_t& seed, std::size_t value) noexcept {
    auto mix = static_cast<std::uint64_t>(seed);
    mix ^= static_cast<std::uint64_t>(value) + hash_mix_constant + (mix << 6U) + (mix >> 2U);
    seed = static_cast<std::size_t>(mix);
}

template<typename T>
inline std::size_t hash_value(const T& value) noexcept(noexcept(std::hash<T> {}(value))) {
    return std::hash<T> {}(value);
}

inline std::size_t hash_value([[maybe_unused]] const environment& env) noexcept { return 0; }

template<typename T>
inline std::size_t hash_value(std::span<T> data) noexcept {
#ifdef XXH128
    return XXH128(data.data(), data.size() * sizeof(T), data.size() /* seed */).low64;
#else
    return XXH64(data.data(), data.size() * sizeof(T), data.size() /* seed */);
#endif
}

inline std::size_t hash_value(const feature_input& input) noexcept {
    // Use the user-defined fingerprint/hash when provided.
    if (input.fingerprint_.has_value()) { return *input.fingerprint_; }
    std::size_t seed {};
    hash_mix(seed, hash_value(input.samplerate_));
    hash_mix(seed, hash_value(input.timedata_));
    hash_mix(seed, hash_value(input.timedata_.size()));
    return seed;
}

template<typename T, typename... Rest>
inline void hash_combine(std::size_t& seed, const T& value, Rest... rest) {
    hash_mix(seed, hash_value(value));
    if constexpr (sizeof...(Rest) > 0) { hash_combine(seed, rest...); }
}

} // namespace ba7lya::dsp
