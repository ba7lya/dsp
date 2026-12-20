#pragma once

#include <cstddef>
#include <span>

#define XXH_INLINE_ALL
#include <xxhash.h>

#include "common.hxx"
#include "features.hxx"

namespace ba7lya::dsp {

// https://www.boost.org/doc/libs/1_87_0/libs/container_hash/doc/html/hash.html#notes_hash_combine
template<typename T, typename... Rest>
inline void hash_combine(std::size_t& seed, const T& v, Rest... rest) {
    std::hash<T> hash_value {};
    seed ^= hash_value(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    if constexpr (sizeof...(Rest) > 0) { hash_combine(seed, rest...); }
}

} // namespace ba7lya::dsp

namespace std {

template<>
struct hash<ba7lya::dsp::Env> {
    size_t operator()([[maybe_unused]] const ba7lya::dsp::Env& env) const noexcept { return 0; }
};

template<typename T>
struct hash<std::span<T>> {
    size_t operator()(std::span<T> arr) const noexcept {
#ifdef XXH128
        return XXH128(arr.data(), arr.size() * sizeof(T), arr.size() /* seed */).low64;
#else
        return XXH64(arr.data(), arr.size() * sizeof(T), arr.size() /* seed */);
#endif
    }
};

template<>
struct hash<ba7lya::dsp::features::Input> {
    size_t operator()(const ba7lya::dsp::features::Input& input) const noexcept {
        // use user-defined fingerprint/hash if provided
        if (input.fingerprint.has_value()) { return input.fingerprint.value(); }
        size_t seed {};
        ba7lya::dsp::hash_combine(seed, input.samplerate);
        ba7lya::dsp::hash_combine(seed, input.timedata);
        ba7lya::dsp::hash_combine(seed, input.timedata.size());
        // ba7lya::dsp::hash_combine(seed, input.spectrum);
        return seed;
    }
};

} // namespace std
