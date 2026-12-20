// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file imaging_example.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <cmath>
#include <numbers>
#include <vector>

#include "anti_imaging_filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 镜像信号发生器
///
class imaging_generator {
public:
    imaging_generator() = default;
    ~imaging_generator() = default;

    /// @brief 生成1kHz信号，并演示上采样2倍时产生的镜像信号
    void generate() {
        double f = 1000;  // 1kHz, 生成1kHz信号
        double fs = 8000; // 8kHz采样率

        int n = 256;
        std::vector<double> signal(n);

        for (int i = 0; i < n; i++) {
            double t = i / fs;
            signal[i] = std::sin(2 * std::numbers::pi_v<double> * f * t);
        }

        // 上采样2倍（无抗镜像滤波）
        std::vector<double> upsampled_no_filter = insert_zeros(signal, 2);
        // 会产生7kHz镜像

        // 上采样2倍（有抗镜像滤波）
        anti_imaging_filter filter(fs, fs * 2, 2);
        std::vector<double> upsampled = insert_zeros(signal, 2);
        std::vector<double> filtered = filter.apply(upsampled, filter.design_filter(128));
        // 镜像被滤除
    }

private:
    /* data */
};

} // namespace ba7lya::dsp
