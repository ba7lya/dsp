// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file signal_generator.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

// 波形类型枚举
enum class waveform_type {
    SINE,     // 正弦波
    SQUARE,   // 方波
    SAWTOOTH, // 锯齿波
    TRIANGLE, // 三角波
    NOISE     // 白噪声
};

///
/// @brief 信号发生模式
///
enum class signal_type {
    SINE,     // 正弦波
    SQUARE,   // 方波
    SAWTOOTH, // 锯齿波
    TRIANGLE, // 三角波
    NOISE     // 白噪声
};

///
/// @brief 信号发生器
///
class signal_generator {
public:
    signal_generator(/* args */);
    ~signal_generator();

private:
    /* data */
};

signal_generator::signal_generator(/* args */) {}

signal_generator::~signal_generator() {}

} // namespace ba7lya::dsp
