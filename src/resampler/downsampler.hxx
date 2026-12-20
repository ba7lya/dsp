// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file downsampler.hxx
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
/// @brief 下采样器
///
class downsampler {
public:
    /// @brief 构造函数
    /// @param M 下采样倍数
    downsampler(const int M)
        : factor_(M) {}

    /// @brief 下采样
    /// @param input 输入信号
    /// @return 下采样后的信号
    std::vector<double> operator()(const std::vector<double>& input) {
        int input_size = input.size();
        int output_size = (input_size + factor_ - 1) / factor_; // 向上取整
        std::vector<double> output(output_size);
        for (int i = 0; i < output_size; i++) { output[i] = input[i * factor_]; }
        return output;
    }

    /// @brief 频谱变化说明
    /// @param fs_orig 原始采样频率
    /// @param f_max 信号最高频率
    void explain_freq_change(const double fs_orig, const double f_max) {
        double fs_new = fs_orig / factor_;
        double new_nyquist = fs_new / 2.0;
        std::cout << "原始采样率: " << fs_orig << " Hz" << std::endl;
        std::cout << "下采样" << factor_ << "倍后: " << fs_new << " Hz" << std::endl;
        std::cout << "新的奈奎斯特频率: " << new_nyquist << " Hz" << std::endl;
        if (f_max > new_nyquist) {
            std::cout << "警告: 信号最高频率 " << f_max << " Hz 将产生混叠!" << std::endl;
            std::cout << "需要抗混叠滤波截止在: " << new_nyquist << " Hz" << std::endl;
        }
    }

private:
    int factor_; // 下采样倍数
};

} // namespace ba7lya::dsp
