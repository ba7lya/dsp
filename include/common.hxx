// SPDX-License-Identifier: MIT

///
/// @file common.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-19
/// @copyright Copyright (c) 2026
///

#ifndef BA7LYA_DSP_COMMON_HXX
#define BA7LYA_DSP_COMMON_HXX

#include <cstdint>
#include <functional>
#include <memory>
#include <memory_resource>
#include <source_location>

#include "config.hxx"

namespace ba7lya::dsp {

enum class log_level : std::uint8_t {
    TRACE = 0,
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL,
};

/// Log function.
using logger
    = std::function<void(log_level level, const char* message, std::source_location location)>;

/// Memory resource.
using std::pmr::memory_resource;

/// Cache (opaque type).
struct cache;

/// Create cache.
DSP_EXPORT std::unique_ptr<cache, void (*)(cache*)> make_cache();

/// The environment structure serves as a (shared) execution context.
struct environment {
    logger logger_ = nullptr;
    memory_resource* mem_resource_ = nullptr;
    cache* cache_ = nullptr;
};

DSP_EXPORT void log(
    const environment& env,
    log_level level,
    const char* msg,
    std::source_location location = std::source_location::current()
);

} // namespace ba7lya::dsp

#endif // BA7LYA_DSP_COMMON_HXX
