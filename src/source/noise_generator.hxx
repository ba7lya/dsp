// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file noise_generator.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include "wave_generator.hxx"

namespace ba7lya::dsp {

// 白噪声发生器
class noise_generator : public wave_generator {
public:
    noise_generator(double amp = 0.5)
        : wave_generator(0, amp, 0) {}

    double generate_sample(double time) override {
        // 线性同余生成器
        seed = (seed * 1103515245 + 12345) & 0x7fffffff;
        double random = (seed / 2147483647.0) * 2.0 - 1.0;
        return amplitude * random;
    }

private:
    unsigned int seed = 12345;
};

} // namespace ba7lya::dsp
