// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file upsampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <iostream>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 上采样器
///
class upsampler {
public:
    /// @brief 构造函数
    /// @param L 上采样倍数
    upsampler(const int L)
        : factor_(L) {}

    /// @brief 上采样
    /// @param input 输入信号
    /// @return 上采样后的信号
    std::vector<double> sample(const std::vector<double>& input) {
        int input_size = input.size();
        int output_size = input_size * factor_;
        std::vector<double> output(output_size, 0.0);
        for (int i = 0; i < input_size; i++) { output[i * factor_] = input[i]; }
        return output;
    }

    /// @brief 频谱变化说明
    /// @param fs_orig 原始采样率
    void explain_freq_change(const double fs_orig) {
        double fs_new = fs_orig * factor_;
        std::cout << "原始采样率: " << fs_orig << " Hz" << std::endl;
        std::cout << "上采样" << factor_ << "倍后: " << fs_new << " Hz" << std::endl;
        std::cout << "会出现镜像频率在: ";
        for (int k = 1; k < factor_; k++) {
            double f_image = fs_orig * k;
            std::cout << f_image << "Hz ";
        }
        std::cout << "附近" << std::endl;
        std::cout << "需要低通滤波器截止在: " << fs_orig / 2 << " Hz" << std::endl;
    }

private:
    int factor_; // 上采样倍数
};

} // namespace ba7lya::dsp
