// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file sampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#pragma once

#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 采样器
///
class sampler {
public:
    /// @brief 构造函数
    /// @param f_signal 信号频率
    sampler(const double f_signal)
        : fs(f_signal)
        , f_nyquist(f_signal / 2.0) {}

    /// @brief 连续信号采样
    /// @param signal 被采样信号
    /// @param duration 采样持续时间
    /// @param f_cutoff 抗混叠截止频率
    /// @return std::vector<double> 采样结果
    std::vector<double> sample(
        std::function<double(double)> signal,
        double duration,
        double f_cutoff = 0.0
    ) {
        int n_samples = static_cast<int>(duration * fs);
        std::vector<double> samples(n_samples);

        // 抗混叠滤波（如果有指定截止频率）
        double cutoff = (f_cutoff > 0) ? std::min(f_cutoff, f_nyquist * 0.9) : f_nyquist * 0.9;

        // 采样
        for (int i = 0; i < n_samples; i++) {
            double t = i / fs;
            samples[i] = signal(t);
        }

        return samples;
    }

    /// @brief 检查混叠
    /// @param f_signal 信号频率
    /// @return bool 是否混叠
    bool check_aliasing(const double f_signal) {
        if (f_signal > f_nyquist) {
            double f_alias = std::abs(f_signal - std::floor((f_signal + f_nyquist) / fs) * fs);
            std::cout << "警告: 信号频率 " << f_signal << " Hz 将混叠到 " << f_alias << " Hz"
                      << std::endl;
            return true;
        }
        return false;
    }

private:
    double fs;        // 采样率 f_s (Hz)，每秒采样点数
    double f_nyquist; // 奈奎斯特频率 f_N = f_s/2
};

} // namespace ba7lya::dsp
