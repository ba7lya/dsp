#include <array>
#include <benchmark/benchmark.h>
#include <memory_resource>
#include <vector>

#include "common.hxx"
#include "features.hxx"
#include "random.hxx"

static constexpr size_t buffer_size = 10000000;

class allocation_counter : public std::pmr::memory_resource {
public:
    explicit allocation_counter(std::pmr::memory_resource* upstream) noexcept
        : upstream_(upstream) {}

    size_t allocated_bytes() const noexcept { return allocated_bytes_; }

protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        allocated_bytes_ += bytes;
        return upstream_->allocate(bytes, alignment);
    }

    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        upstream_->deallocate(p, bytes, alignment);
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return upstream_->is_equal(other);
    }

private:
    std::pmr::memory_resource* upstream_;
    size_t allocated_bytes_ { 0 };
};

struct owning_input {
    float samplerate_;
    std::vector<float> timedata_;
    std::vector<std::complex<float>> spectrum_;

    operator ba7lya::dsp::features::Input() const { // NOLINT(*explicit-conversions)
        return {
            .samplerate = samplerate_,
            .timedata = timedata_,
            .spectrum = spectrum_,
            .fingerprint = {},
        };
    }
};

static owning_input make_random_input(float samplerate, size_t size) {
    return owning_input {
        .samplerate_ = samplerate,
        .timedata_ = make_random_vector<float>(size, -1.0, 1.0),
        .spectrum_ = make_random_vector<std::complex<float>>(size, -1.0, 1.0),
    };
}

template<typename Func, typename... Args>
static void run_default(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    ba7lya::dsp::Env env {};
    env.mem_resource = &new_delete_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         auto _ : state) {
        auto result = func(env, input, args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
static void run_cached(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    auto cache = ba7lya::dsp::make_cache();
    ba7lya::dsp::Env env {};
    env.mem_resource = &new_delete_resource;
    env.cache = cache.get();

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         auto _ : state) {
        auto result = func(env, input, args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
static void run_monotonic(benchmark::State& state, Func func, Args... args) {
    std::vector<std::byte> buffer(buffer_size);
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    std::pmr::monotonic_buffer_resource buffer_resource { buffer.data(),
                                                          buffer.size(),
                                                          &new_delete_resource };
    ba7lya::dsp::Env env {};
    env.mem_resource = &buffer_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         auto _ : state) {
        state.PauseTiming();
        buffer_resource.release();
        state.ResumeTiming();

        auto result = func(env, input, args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

template<typename Func, typename... Args>
static void run_pool(benchmark::State& state, Func func, Args... args) {
    allocation_counter new_delete_resource { std::pmr::new_delete_resource() };
    std::pmr::pool_options pool_options {};
    pool_options.largest_required_pool_block = buffer_size;
    std::pmr::unsynchronized_pool_resource pool_resource { pool_options, &new_delete_resource };
    ba7lya::dsp::Env env {};
    env.mem_resource = &pool_resource;

    const auto input = make_random_input(1, state.range(0));
    for ([[maybe_unused]]
         auto _ : state) {
        auto result = func(env, input, args...);
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * state.range(0));
    state.counters["allocated_bytes"] = static_cast<double>(new_delete_resource.allocated_bytes());
}

constexpr size_t vec_size = 65536;

BENCHMARK_CAPTURE(run_default, peak_amplitude, ba7lya::dsp::features::peak_amplitude)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, energy, ba7lya::dsp::features::energy)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, rms, ba7lya::dsp::features::rms)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, crest_factor, ba7lya::dsp::features::crest_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, impulse_factor, ba7lya::dsp::features::impulse_factor)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, clearance_factor, ba7lya::dsp::features::clearance_factor)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, shape_factor, ba7lya::dsp::features::shape_factor)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, skewness, ba7lya::dsp::features::skewness)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, kurtosis, ba7lya::dsp::features::kurtosis)->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, zero_crossing_rate, ba7lya::dsp::features::zero_crossing_rate)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, partial_power, ba7lya::dsp::features::partial_power, 0.1F, 0.2F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(
    run_default,
    spectral_peak_frequency,
    ba7lya::dsp::features::spectral_peak_frequency
)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_centroid, ba7lya::dsp::features::spectral_centroid)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_variance, ba7lya::dsp::features::spectral_variance)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_skewness, ba7lya::dsp::features::spectral_skewness)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_kurtosis, ba7lya::dsp::features::spectral_kurtosis)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_rolloff, ba7lya::dsp::features::spectral_rolloff, 0.9F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_entropy, ba7lya::dsp::features::spectral_entropy)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_default, spectral_flatness, ba7lya::dsp::features::spectral_flatness)
    ->Arg(vec_size);

BENCHMARK_CAPTURE(run_monotonic, spectral_rolloff, ba7lya::dsp::features::spectral_rolloff, 0.9F)
    ->Arg(vec_size);
BENCHMARK_CAPTURE(run_pool, spectral_rolloff, ba7lya::dsp::features::spectral_rolloff, 0.9F)
    ->Arg(vec_size);

BENCHMARK_MAIN();
