// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file common.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-21
/// @copyright Copyright (c) 2026
///

#include "common.hxx"

#include <memory>
#include <source_location>

#include "cache.hxx"

namespace {

template<typename T>
void delete_func(T* ptr) {
    delete ptr; // NOLINT(cppcoreguidelines-owning-memory)
}

} // namespace

namespace ba7lya::dsp {

std::unique_ptr<cache, void (*)(cache*)> make_cache() { return { new cache, &delete_func<cache> }; }

void log(const environment& env, log_level level, const char* msg, std::source_location location) {
    if (env.logger_ != nullptr) { env.logger_(level, msg, location); }
}

} // namespace ba7lya::dsp
