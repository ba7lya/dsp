// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <algorithm>
#include <benchmark/benchmark.h>
#include <cstddef>
#include <functional>
#include <numeric>
#include <random>
#include <vector>
#define XXH_INLINE_ALL
#include <xxhash.h>

namespace {

std::vector<float> make_random_values(size_t size) {
    // A fixed seed keeps benchmark inputs reproducible and avoids std::random_device
    // blocking on low-entropy CI runners; predictable inputs are intentional here.
    // NOLINTNEXTLINE(bugprone-random-generator-seed,cert-msc32-c,cert-msc51-cpp)
    std::mt19937 engine { 0x5EEDU };
    std::uniform_real_distribution<float> distribution(-1.0F, 1.0F);
    std::vector<float> values(size);
    std::ranges::generate(values, [&] { return distribution(engine); });
    return values;
}

void benchmark_sum(benchmark::State& state) {
    const auto vec = make_random_values(static_cast<size_t>(state.range()));
    for ([[maybe_unused]]
         const auto _ : state) {
        auto sum = std::accumulate(vec.begin(), vec.end(), 0.0F);
        benchmark::DoNotOptimize(sum);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

void benchmark_std_hash(benchmark::State& state) {
    const auto vec = make_random_values(static_cast<size_t>(state.range()));
    for ([[maybe_unused]]
         const auto _ : state) {
        size_t hash = vec.size();
        for (const auto value : vec) { hash ^= std::hash<float> {}(value); }
        benchmark::DoNotOptimize(hash);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

template<typename F>
void benchmark_xxhash(benchmark::State& state, F hash_func) {
    const auto vec = make_random_values(static_cast<size_t>(state.range()));
    for ([[maybe_unused]]
         const auto _ : state) {
        auto hash = hash_func(vec.data(), vec.size() * sizeof(float), 0 /* seed */);
        benchmark::DoNotOptimize(hash);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
}

} // namespace

constexpr size_t vec_size = 65536;
BENCHMARK(benchmark_sum)->Arg(vec_size);
BENCHMARK(benchmark_std_hash)->Arg(vec_size);
BENCHMARK_CAPTURE(benchmark_xxhash, xxh32, XXH32)->Arg(vec_size);
BENCHMARK_CAPTURE(benchmark_xxhash, xxh64, XXH64)->Arg(vec_size);
#ifdef XXH128
BENCHMARK_CAPTURE(benchmark_xxhash, xxh128, XXH128)->Arg(vec_size);
#endif

BENCHMARK_MAIN();
