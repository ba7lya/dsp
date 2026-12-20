// SPDX-License-Identifier: MIT

#ifndef BA7LYA_DSP_BENCHMARK_RANDOM_HXX
#define BA7LYA_DSP_BENCHMARK_RANDOM_HXX

#include <complex>
#include <random>
#include <type_traits>
#include <vector>

template<typename T, typename = void>
struct uniform_distribution;

template<typename T>
struct uniform_distribution<T, std::enable_if_t<std::is_integral_v<T>>> {
    constexpr uniform_distribution(T min, T max)
        : base_(min, max) {}

    template<typename Engine>
    T operator()(Engine& engine) {
        return base_(engine);
    }

    std::uniform_int_distribution<T> base_;
};

template<typename T>
struct uniform_distribution<T, std::enable_if_t<std::is_floating_point_v<T>>> {
    constexpr uniform_distribution(T min, T max)
        : base_(min, max) {}

    template<typename Engine>
    T operator()(Engine& engine) {
        return base_(engine);
    }

    std::uniform_real_distribution<T> base_;
};

template<typename T>
struct uniform_distribution<std::complex<T>> {
    constexpr uniform_distribution(std::complex<T> min, std::complex<T> max)
        : base_real_(min.real(), max.real())
        , base_imag_(min.imag(), max.imag()) {}

    template<typename Engine>
    std::complex<T> operator()(Engine& engine) {
        return { base_real_(engine), base_imag_(engine) };
    }

    uniform_distribution<T> base_real_;
    uniform_distribution<T> base_imag_;
};

template<typename T>
static std::vector<T> make_random_vector(size_t size, T min, T max) {
    std::random_device device;
    std::default_random_engine engine { device() };
    uniform_distribution<T> dist(min, max);

    std::vector<T> result(size);
    std::generate(result.begin(), result.end(), [&] { return dist(engine); });
    return result;
}

#endif // BA7LYA_DSP_BENCHMARK_RANDOM_HXX
