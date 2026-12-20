// SPDX-License-Identifier: MIT

#ifndef BA7LYA_DSP_CACHE_HXX
#define BA7LYA_DSP_CACHE_HXX

#include <array>
#include <cstddef>
#include <functional> // invoke, hash
#include <tuple>
#include <type_traits>
#include <utility> // as_const, forward, move, pair

#include "hash.hxx"

namespace ba7lya::dsp {

/// Fixed-capacity FIFO storage with linear-scan lookup.
template<typename Key, typename T, std::size_t N = 16>
class ring_buffer_storage {
public:
    [[nodiscard]]
    std::size_t size() const noexcept {
        return size_;
    }

    T& insert(Key key, T value) {
        if (auto* existing = find(key)) {
            *existing = std::move(value);
            return *existing;
        }
        auto& entry = buffer_[write_];
        entry.first = key;
        entry.second = std::move(value);
        write_ = (write_ + 1) % N;
        if (size_ == N) {
            read_ = (read_ + 1) % N; // overwrite oldest entry
        }
        else { ++size_; }
        return entry.second;
    }

    [[nodiscard]]
    const T* find(Key key) const noexcept {
        for (std::size_t i = 0; i < size_; ++i) {
            const auto idx = (read_ + i) % N;
            if (buffer_[idx].first == key) { return &buffer_[idx].second; }
        }
        return nullptr;
    }

    [[nodiscard]]
    T* find(Key key) noexcept {
        return const_cast<T*>(std::as_const(*this).find(key));
    }

private:
    std::array<std::pair<Key, T>, N> buffer_ {};
    std::size_t size_ { 0 };
    std::size_t write_ { 0 };
    std::size_t read_ { 0 };
};

/// Cache key: hashed function identity + hashed arguments.
struct cache_key {
    std::size_t hash_func_;
    std::size_t hash_args_;
    auto operator<=>(const cache_key&) const = default;
};

struct cache {
    template<typename T>
    using storage = ring_buffer_storage<cache_key, T>;

    std::tuple<storage<int>, storage<float>> storages_;

    template<typename T>
    [[nodiscard]]
    const T* find(cache_key key) const noexcept {
        return std::get<storage<T>>(storages_).find(key);
    }

    template<typename T>
    T& insert(cache_key key, T value) {
        return std::get<storage<T>>(storages_).insert(key, std::move(value));
    }
};

template<typename Func, typename... Args>
auto cached(cache* cache_ptr, Func func, Args&&... args) {
    static_assert(std::is_invocable_v<Func, Args...>);
    using result_type = std::remove_cvref_t<std::invoke_result_t<Func, Args...>>;

    const auto invoke = [&] { return std::invoke(func, std::forward<Args>(args)...); };
    if (cache_ptr == nullptr) { return invoke(); }

    cache_key key {
        .hash_func_ = std::hash<Func> {}(func),
        .hash_args_ = {},
    };
    hash_combine(key.hash_args_, args...);

    if (const auto* value_ptr = cache_ptr->template find<result_type>(key)) { return *value_ptr; }
    return cache_ptr->insert(key, invoke());
}

} // namespace ba7lya::dsp

#endif // BA7LYA_DSP_CACHE_HXX
