// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file anti_alias_filter.hxx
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
#include <stdexcept>
#include <string>
#include <vector>

namespace ba7lya::dsp {

// 抗混叠滤波器规格
struct anti_alias_specs {
    double passband_edge;   // 通带边界
    double stopband_edge;   // 阻带边界
    double passband_ripple; // 通带纹波 (dB)
    double stopband_atten;  // 阻带衰减 (dB)
    int min_order;          // 最小阶数

    anti_alias_specs(double f_s_new) {
        passband_edge = f_s_new / 2.0 * 0.8; // 80%奈奎斯特
        stopband_edge = f_s_new / 2.0 * 1.2; // 120%奈奎斯特
        passband_ripple = 0.1;               // 0.1dB
        stopband_atten = 60.0;               // 60dB
        min_order = 64;
    }
};

///
/// @brief 抗混叠滤波器
///
class anti_alias_filter {
public:
    enum class anti_alias_filter_type { BUTTERWORTH, CHEBYSHEV, ELLIPTIC, KAISER };

    anti_alias_filter(
        double cutoff_freq,
        double sampling_rate,
        anti_alias_filter_type type = anti_alias_filter_type::BUTTERWORTH
    ) {
        design_filter(cutoff_freq, sampling_rate, type);
    }

    void design_filter(double cutoff_freq, double sampling_rate, anti_alias_filter_type type) {
        double normalized_cutoff = cutoff_freq / (sampling_rate / 2.0);

        switch (type) {
        case anti_alias_filter_type::BUTTERWORTH: coeffs = designButterworth(normalized_cutoff); break;
        case anti_alias_filter_type::CHEBYSHEV:
            coeffs = designChebyshev(normalized_cutoff, 0.5); // 0.5dB纹波
            break;
        case anti_alias_filter_type::KAISER:
            coeffs = designKaiserWindow(normalized_cutoff, 60.0); // 60dB衰减
            break;
        }

        order = coeffs.size() - 1;
    }

    // 应用抗混叠滤波
    std::vector<double> apply(const std::vector<double>& signal) {
        int n = signal.size();
        std::vector<double> filtered(n, 0.0);

        for (int i = 0; i < n; i++) {
            for (int k = 0; k <= order; k++) {
                if (i - k >= 0) { filtered[i] += coeffs[k] * signal[i - k]; }
            }
        }

        return filtered;
    }

private:
    std::vector<double> coeffs;
    int order;
};

///
/// @brief 抗混叠滤波器
///
class anti_alias_filter {
private:
    double f_s_old;  // 原采样率
    double f_s_new;  // 新采样率
    double f_cutoff; // 截止频率

public:
    anti_alias_filter(double fs_old, double fs_new)
        : f_s_old(fs_old)
        , f_s_new(fs_new) {
        // 截止频率 = 新奈奎斯特频率 × 安全系数
        f_cutoff = (f_s_new / 2.0) * 0.9; // 90%安全余量

        // 必须小于原奈奎斯特频率
        f_cutoff = std::min(f_cutoff, f_s_old / 2.0 * 0.95);
    }

    // 设计滤波器
    std::vector<double> design_filter(int order) {
        // 归一化截止频率
        double omega_c = 2.0 * std::numbers::pi_v<double> * f_cutoff / f_s_old;

        // 设计低通滤波器（窗口法）
        std::vector<double> coeffs(order + 1);

        for (int n = 0; n <= order; n++) {
            double n_centered = n - order / 2.0;

            if (std::fabs(n_centered) < 1e-10) { coeffs[n] = omega_c / std::numbers::pi_v<double>; }
            else {
                coeffs[n] = sin(omega_c * n_centered) / (std::numbers::pi_v<double> * n_centered);
            }

            // 汉明窗
            double window = 0.54 - 0.46 * cos(2.0 * std::numbers::pi_v<double> * n / order);
            coeffs[n] *= window;
        }

        return coeffs;
    }

    /// @brief 应用滤波器
    /// @param signal 输入信号
    /// @param coeffs 滤波器系数
    /// @return 滤波后的信号
    std::vector<double> apply(
        const std::vector<double>& signal,
        const std::vector<double>& coeffs
    ) {
        int n = signal.size();
        int m = coeffs.size();
        std::vector<double> filtered(n, 0.0);

        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                if (i - k >= 0) { filtered[i] += coeffs[k] * signal[i - k]; }
            }
        }

        return filtered;
    }
};

///
/// @brief 重采样滤波器设计器
///
class resampling_filter_designer {
public:
    /// @brief 抗混叠滤波器(下采样前)
    /// @param original_fs 原采样率
    /// @param new_fs 新采样率
    /// @param signal_max_freq 信号最大频率
    /// @return FilterSpecs
    FilterSpecs design_anti_alias_filter(
        double original_fs,
        double new_fs,
        double signal_max_freq
    ) {
        FilterSpecs specs;

        // 截止频率 = min(原奈奎斯特, 新奈奎斯特)
        specs.cutoff_frequency = std::min(original_fs / 2, new_fs / 2) * 0.9;

        // 需要足够的衰减
        specs.stopband_attenuation = 60.0; // 60dB
        specs.passband_ripple = 0.1;       // 0.1dB

        return specs;
    }

    /// @brief 抗镜像滤波器(上采样后)
    /// @param original_fs 原采样率
    /// @param new_fs 新采样率
    /// @return FilterSpecs
    FilterSpecs design_anti_imaging_filter(double original_fs, double new_fs) {
        FilterSpecs specs;

        // 截止频率 = 原奈奎斯特频率
        specs.cutoff_frequency = original_fs / 2 * 0.9;

        // 需要抑制镜像频率
        specs.stopband_attenuation = 80.0; // 80dB
        specs.passband_ripple = 0.05;      // 0.05dB

        return specs;
    }
};

} // namespace ba7lya::dsp
