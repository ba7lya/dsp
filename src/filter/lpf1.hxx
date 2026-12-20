// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file lpf.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <cmath>
#include <fstream>
#include <iostream>
#include <numbers>
#include <vector>

namespace ba7lya::dsp {

constexpr double pi = std::numbers::pi_v<double>;

///
/// @brief 最简单的一阶RC低通滤波器
///
class lpf {
public:
    // 构造函数
    lpf(double cutoff_freq = 1000.0, double sample_freq = 44100.0)
        : previous(0.0)
        , initialized(false) {
        set_cutoff(cutoff_freq, sample_freq);
    }

    // 设置截止频率
    void set_cutoff(double cutoff_freq, double sample_freq) {
        double RC = 1.0 / (2.0 * pi * cutoff_freq);
        double dt = 1.0 / sample_freq;
        alpha = dt / (RC + dt);
    }

    // 处理单个采样
    double process(double input) {
        if (!initialized) {
            previous = input;
            initialized = true;
        }

        // 一阶递归滤波公式: y[n] = α * x[n] + (1-α) * y[n-1]
        double output = alpha * input + (1.0 - alpha) * previous;
        previous = output;
        return output;
    }

    // 处理整个信号
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(input.size());
        for (double sample : input) { output.push_back(process(sample)); }
        return output;
    }

    // 重置滤波器状态
    void reset() {
        previous = 0.0;
        initialized = false;
    }

private:
    double alpha;     // 滤波器系数
    double previous;  // 前一个输出值
    bool initialized; // 是否已初始化
};

} // namespace ba7lya::dsp
