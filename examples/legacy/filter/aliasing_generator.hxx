// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file aliasing_example.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <iostream>
#include <numbers>
#include <vector>

#include "filter/anti_alias_filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 混叠发生器
///
class aliasing_generator {
public:
    ///
    /// @brief 高频信号被低频采样产生的混叠
    ///
    void demonstrate_aliasing() {
        double f_signal = 60; // Hz，信号频率
        double fs = 50;       // Hz，采样率不足

        // 计算混叠频率
        double aliased_freq = calc_alias_freq(f_signal, fs);
        // 结果：混叠到 10Hz
    }

    ///
    /// @brief 下采样时的混叠
    ///
    void demonstrate_aliasing_2() {
        // 生成测试信号：1kHz + 8kHz
        double f1 = 1000;  // 1kHz信号
        double f2 = 8000;  // 8kHz信号(将产生混叠)
        double fs = 10000; // 10kHz采样率

        int n = 1024;
        std::vector<double> signal(n);

        for (int i = 0; i < n; i++) {
            double t = i / fs;
            signal[i] = std::sin(2 * std::numbers::pi_v<double> * f1 * t)
                      + 0.5 * std::sin(2 * std::numbers::pi_v<double> * f2 * t);
        }

        // 下采样2倍(无抗混叠滤波)
        std::vector<double> downsampled_no_filter = downsample(signal, 2);
        // 8kHz信号会混叠到2kHz

        // 下采样2倍(有抗混叠滤波)
        anti_alias_filter filter(fs, fs / 2);
        std::vector<double> filtered = filter.apply(signal, filter.design_filter(64));
        std::vector<double> downsampled_filtered = downsample(filtered, 2);
        // 8kHz信号被滤除，无混叠
    }

    /// @brief 生成混叠信号
    /// @param f_signal 原始信号频率 (Hz)
    /// @param fs 采样频率 (Hz) - 故意设置过低
    /// @param duration 持续时间 (秒)
    /// @param amplitude 振幅
    /// @return 混叠信号
    std::vector<float> generate_aliased_sine(
        float f_signal,
        float fs,
        float duration,
        float amplitude = 1.0f
    ) {
        // 计算总样本数
        size_t num_samples = static_cast<size_t>(fs * duration);
        std::vector<float> signal(num_samples);

        float f_nyquist = fs / 2.0f;                   // 奈奎斯特频率
        float f_alias = calc_alias_freq(f_signal, fs); // 计算混叠频率

        std::cout << "原始频率: " << f_signal << " Hz\n";
        std::cout << "采样率: " << fs << " Hz\n";
        std::cout << "奈奎斯特频率: " << f_nyquist << " Hz\n";
        std::cout << "混叠频率: " << f_alias << " Hz\n";
        std::cout << "k值: " << calculate_k(f_signal, fs) << "\n";

        // 生成信号
        for (size_t n = 0; n < num_samples; ++n) {
            float t = n / fs;
            // 原始高频信号
            signal[n] = amplitude * std::sin(2.0f * std::numbers::pi_v<double> * f_signal * t);
        }

        return signal;
    }

    /// @brief 计算混叠频率
    /// @param f 信号频率
    /// @param fs 采样频率
    /// @return
    double calc_alias_freq(const double f, const double fs) {
        double f_nyquist = fs / 2.0f;     // 奈奎斯特频率
        if (f <= f_nyquist) { return f; } // 无混叠

        int k = static_cast<int>(std::floor(f / f_nyquist)); // 计算k值
        int k = std::floor((f + f_nyquist) / fs);

        double f_alias = std::fabs(f - k * fs); // 计算混叠频率

        while (f_alias > f_nyquist) {
            f_alias = std::fabs(f_alias - fs);
        } // 确保在 [0, nyquist] 范围内
        return f_alias;
    }

    float calc_alias_freq(const float f, const float fs) {
        float f_nyquist = fs / 2.0f;
        if (f <= f_nyquist) { return f; } // 如果已经在奈奎斯特范围内

        // 方法1：使用 round
        int k = static_cast<int>(std::round(f / fs));
        float f_alias = std::abs(f - k * fs);

        // 方法2：使用 while 循环确保在范围内
        while (f_alias > f_nyquist) { f_alias = std::abs(f_alias - fs); }

        return f_alias;
    }

    // 更高效的实现
    float calc_alias_freq(const float f, const float fs) {
        float f_nyquist = fs / 2.0f;
        if (f <= f_nyquist) { return f; }
        float normalized = f / fs;                              // 计算归一化频率（0到1）
        float fractional = normalized - std::round(normalized); // 取小数部分，映射到 [-0.5, 0.5]
        float f_alias = std::abs(fractional * fs);              // 转换为实际频率
        if (f_alias > f_nyquist) { f_alias = fs - f_alias; }    // 如果为负，取对称值
        return f_alias;
    }

    /// @brief 计算k值
    /// @param f 信号频率
    /// @param fs 采样频率
    /// @return
    static int calculate_k(const float f, const float fs) {
        return static_cast<int>(std::floor(2.0f * f / fs));
    }
};

} // namespace ba7lya::dsp
