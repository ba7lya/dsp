// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file sinusoid_generator.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numbers>
#include <vector>

namespace ba7lya::dsp {

// 常量定义
constexpr double pi = std::numbers::pi_v<double>;
constexpr double pi2 = 2.0 * pi;

// 音频格式定义
struct audio_format {
    int get_total_samples() const { return sample_rate * duration; }

    int get_byte_rate() const { return sample_rate * channels * (bits_per_sample / 8); }

    int get_block_align() const { return channels * (bits_per_sample / 8); }

    int sample_rate = 44100;  // 采样率 (Hz)
    int bits_per_sample = 16; // 位深度
    int channels = 1;         // 声道数 (1=单声道, 2=立体声)
    int duration = 5;         // 持续时间 (秒)
};

} // namespace ba7lya::dsp
