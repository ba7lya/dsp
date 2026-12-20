// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file rational_resampler.hxx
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
#include <numeric>
#include <stdexcept>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 有理数重采样器
///
class rational_resampler {
public:
    /// @brief 构造函数
    /// @param up_factor 上采样因子
    /// @param down_factor 下采样因子
    rational_resampler(const int up_factor, const int down_factor)
        : L(up_factor)
        , M(down_factor) {
        design_resampling_filter(); // 设计抗混叠/抗镜像滤波器
    }

    /// @brief 构造函数
    /// @param up_factor 上采样因子
    /// @param down_factor 下采样因子
    rational_resampler(const int up_factor, const int down_factor)
        : L(up_factor)
        , M(down_factor) {
        int gcd = std::gcd(L, M); // 简化比例
        L /= gcd;
        M /= gcd;
    }

    // 设计重采样滤波器
    void design_resampling_filter() {
        // 确定滤波器参数
        double normalized_cutoff = 1.0 / std::max(L, M);
        filter_order = calculateOptimalFilterOrder(normalized_cutoff);

        // 使用窗口法设计 FIR 滤波器
        filter_coeffs.resize(filter_order + 1);
        for (int n = 0; n <= filter_order; n++) {
            double n_centered = n - filter_order / 2.0;
            if (fabs(n_centered) < 1e-10) { filter_coeffs[n] = 2.0 * normalized_cutoff; }
            else {
                filter_coeffs[n]
                    = sin(2.0 * std::numbers::pi_v<double> * normalized_cutoff * n_centered)
                    / (std::numbers::pi_v<double> * n_centered);
            }
            // 应用窗函数(汉明窗)
            double window = 0.54 - 0.46 * cos(2.0 * std::numbers::pi_v<double> * n / filter_order);
            filter_coeffs[n] *= window;
        }
    }

    /// @brief 重采样
    /// @param input 输入信号
    /// @return 重采样后的信号
    std::vector<double> resample(const std::vector<double>& input) {
        std::vector<double> upsampled = upsample(input, L);                   // 1. 上采样(插值)
        std::vector<double> filtered = applyAntiImagingFilter(upsampled);     // 2. 抗镜像滤波
        std::vector<double> filtered = apply_filter(upsampled, filter_coeffs); // 3. 抗混叠滤波
        std::vector<double> downsampled = downsample(filtered, M);            // 4. 下采样(抽取)
        return downsampled;
    }

    // 上采样(插值)
    std::vector<double> upsample(const std::vector<double>& input, int factor) {
        int input_size = input.size();
        int output_size = input_size * factor;
        std::vector<double> output(output_size, 0.0);
        for (int i = 0; i < input_size; i++) { output[i * factor] = input[i]; }
        return output;
    }

    // 下采样(抽取)
    std::vector<double> downsample(const std::vector<double>& input, int factor) {
        int input_size = input.size();
        int output_size = (input_size + factor - 1) / factor; // 向上取整
        std::vector<double> output(output_size);
        for (int i = 0; i < output_size; i++) { output[i] = input[i * factor]; }
        return output;
    }

    // 应用 FIR 滤波器
    std::vector<double> apply_filter(
        const std::vector<double>& input,
        const std::vector<double>& coeffs
    ) {
        int input_size = input.size();
        int coeff_size = coeffs.size();
        int output_size = input_size;

        std::vector<double> output(output_size, 0.0);

        for (int n = 0; n < output_size; n++) {
            for (int k = 0; k < coeff_size; k++) {
                int idx = n - k;
                if (idx >= 0 && idx < input_size) { output[n] += coeffs[k] * input[idx]; }
            }
        }

        return output;
    }

    // 计算新采样率
    double calculate_new_sampling_rate(double original_fs) { return original_fs * L / M; }

    double calculate_new_rate(double original_fs) { return original_fs * L / M; }

private:
    int L; // 上采样因子
    int M; // 下采样因子
    std::vector<double> filter_coeffs;
    int filter_order;
};

} // namespace ba7lya::dsp
