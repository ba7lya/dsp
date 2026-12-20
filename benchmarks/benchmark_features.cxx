// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <algorithm>
#include <benchmark/benchmark.h>
#include <complex>
#include <cstddef>
#include <memory_resource>
#include <random>
#include <utility>
#include <vector>

#include "common.hxx"
#include "features.hxx"

namespace {

constexpr size_t buffer_size = 10000000;

class allocation_counter : public std::pmr::memory_resource {
public:
    explicit allocation_counter(std::pmr::memory_resource* upstream) noexcept
        : upstream_(upstream) {}

    [[nodiscard]]
    size_t allocated_bytes() const noexcept {
        return allocated_bytes_;
    }

private:
    void* do_allocate(size_t bytes, size_t alignment) override {
        allocated_bytes_ += bytes;
        return upstream_->allocate(bytes, alignment);
    }

    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        upstream_->deallocate(p, bytes, alignment);
    }

    [[nodiscard]]
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return upstream_->is_equal(other);
    }

    std::pmr::memory_resource* upstream_;
    size_t allocated_bytes_ { 0 };
};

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

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters) - samplerate, count.
owning_input make_random_input(float samplerate, size_t size) {
    // A fixed seed keeps benchmark inputs reproducible and avoids std::random_device
    // blocking on low-entropy CI runners; predictable inputs are intentional here.
    // NOLINTNEXTLINE(bugprone-random-generator-seed,cert-msc32-c,cert-msc51-cpp)
    std::mt19937 engine { 0x5EEDU };
    std::uniform_real_distribution<float> distribution(-1.0F, 1.0F);
    std::vector<float> timedata(size);
    std::vector<std::complex<float>> spectrum(size);
    std::ranges::generate(timedata, [&] { return distribution(engine); });
    std::ranges::generate(spectrum, [&] {
        return std::complex<float> { distribution(engine), distribution(engine) };
    });
    return owning_input {
        .samplerate_ = samplerate,
        .timedata_ = std::move(timedata),
        .spectrum_ = std::move(spectrum),
    };
}

template<typename Func, typename... Args>
void run_default(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    ba7lya::dsp::environment env {};
    env.mem_resource_ = &new_delete_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         const auto _ : state) {
        auto result = func(env, static_cast<ba7lya::dsp::feature_input>(input), args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
void run_cached(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    const auto cache = ba7lya::dsp::make_cache();
    ba7lya::dsp::environment env {};
    env.mem_resource_ = &new_delete_resource;
    env.cache_ = cache.get();

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         const auto _ : state) {
        auto result = func(env, static_cast<ba7lya::dsp::feature_input>(input), args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
void run_monotonic(benchmark::State& state, Func func, Args... args) {
    std::vector<std::byte> buffer(buffer_size);
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    std::pmr::monotonic_buffer_resource buffer_resource { buffer.data(),
                                                          buffer.size(),
                                                          &new_delete_resource };
    ba7lya::dsp::environment env {};
    env.mem_resource_ = &buffer_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         const auto _ : state) {
        state.PauseTiming();
        buffer_resource.release();
        state.ResumeTiming();

        auto result = func(env, static_cast<ba7lya::dsp::feature_input>(input), args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
void run_pool(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    std::pmr::pool_options pool_options {};
    pool_options.largest_required_pool_block = buffer_size;
    std::pmr::unsynchronized_pool_resource pool_resource { pool_options, &new_delete_resource };
    ba7lya::dsp::environment env {};
    env.mem_resource_ = &pool_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         const auto _ : state) {
        auto result = func(env, static_cast<ba7lya::dsp::feature_input>(input), args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

} // namespace

constexpr size_t vec_size = 65536;

BENCHMARK_CAPTURE(run_default, peak_amplitude, ba7lya::dsp::peak_amplitude)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, energy, ba7lya::dsp::energy)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, rms, ba7lya::dsp::rms)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, crest_factor, ba7lya::dsp::crest_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, impulse_factor, ba7lya::dsp::impulse_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, clearance_factor, ba7lya::dsp::clearance_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, shape_factor, ba7lya::dsp::shape_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, skewness, ba7lya::dsp::skewness)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, kurtosis, ba7lya::dsp::kurtosis)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, zero_crossing_rate, ba7lya::dsp::zero_crossing_rate)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, partial_power, ba7lya::dsp::partial_power, 0.1F, 0.2F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_peak_frequency, ba7lya::dsp::spectral_peak_frequency)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_centroid, ba7lya::dsp::spectral_centroid)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_variance, ba7lya::dsp::spectral_variance)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_skewness, ba7lya::dsp::spectral_skewness)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_kurtosis, ba7lya::dsp::spectral_kurtosis)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_rolloff, ba7lya::dsp::spectral_rolloff, 0.9F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_entropy, ba7lya::dsp::spectral_entropy)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_flatness, ba7lya::dsp::spectral_flatness)->Arg(vec_size);

BENCHMARK_CAPTURE(run_monotonic, spectral_rolloff, ba7lya::dsp::spectral_rolloff, 0.9F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_pool, spectral_rolloff, ba7lya::dsp::spectral_rolloff, 0.9F)->Arg(vec_size);

BENCHMARK_MAIN();
