// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file lpf2.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <iostream>
#include <vector>

namespace ba7lya::dsp {

// 最简化的低通滤波函数

// 核心公式
// y[n] = α * x[n] + (1-α) * y[n-1]
//
// α = 2πfc / (2πfc + fs)
// 或
// α = T / (RC + T)  其中 T = 1/fs, RC = 1/(2πfc)

// 单次滤波
float simple_low_pass(float input, float& previous, float alpha) {
    float output = alpha * input + (1.0f - alpha) * previous;
    previous = output;
    return output;
}

// 批量滤波
std::vector<float> simple_low_pass_batch(const std::vector<float>& input, float cutoff, float fs) {
    std::vector<float> output;
    output.reserve(input.size());

    // 计算系数
    float alpha = 2.0f * 3.1415926f * cutoff / (2.0f * 3.1415926f * cutoff + fs);

    float previous = 0.0f;
    for (float sample : input) {
        float filtered = simple_low_pass(sample, previous, alpha);
        output.push_back(filtered);
    }

    return output;
}

} // namespace ba7lya::dsp
