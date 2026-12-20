// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file lpf1.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

// 完整的简单低通滤波器
class lpf {
public:
    // 初始化滤波器
    lpf(double fc = 1000.0, double samplingFreq = 44100.0)
        : cutoff(fc)
        , fs(samplingFreq)
        , y_prev(0.0)
        , x_prev(0.0) {
        update_coefficient();
    }

    // 更新滤波器系数
    void update_coefficient() {
        // 方法1: 一阶RC滤波器的离散化
        double RC = 1.0 / (2.0 * PI * cutoff);
        double T = 1.0 / fs;
        alpha = T / (RC + T);

        // 或者更简单的方法2: 直接计算
        // alpha = 2.0 * PI * cutoff / (2.0 * PI * cutoff + fs);
    }

    // 设置截止频率
    void set_cutoff(double fc) {
        cutoff = fc;
        update_coefficient();
    }

    // 设置采样率
    void set_sampling_rate(double samplingFreq) {
        fs = samplingFreq;
        update_coefficient();
    }

    // 方法1: 递归实现（IIR形式） - 最简单！
    double filter_recursive(double input) {
        double output = alpha * input + (1.0 - alpha) * y_prev;
        y_prev = output;
        return output;
    }

    // 方法2: 非递归实现（差分方程形式）
    double filter_difference(double input) {
        double output = alpha * input + alpha * x_prev;
        x_prev = input;
        return output;
    }

    // 批量处理信号
    std::vector<double> process_signal(const std::vector<double>& input, bool recursive = true) {
        std::vector<double> output;
        output.reserve(input.size());

        // 重置状态
        y_prev = 0.0;
        x_prev = 0.0;

        for (double sample : input) {
            if (recursive) { output.push_back(filter_recursive(sample)); }
            else { output.push_back(filter_difference(sample)); }
        }

        return output;
    }

    // 获取滤波器系数
    double get_alpha() const { return alpha; }

    // 计算频率响应
    double frequency_response(double freq) {
        double omega = 2.0 * PI * freq / fs;
        double cos_omega = cos(omega);

        // 幅度响应
        double magnitude
            = alpha / sqrt(1.0 - 2.0 * (1.0 - alpha) * cos_omega + (1.0 - alpha) * (1.0 - alpha));
        return magnitude;
    }

    // 计算-3dB点（实际截止频率）
    double get_actual_cutoff() {
        return acos(1.0 - (alpha * alpha) / (2.0 * (1.0 - alpha))) * fs / (2.0 * PI);
    }

private:
    double cutoff; // 截止频率 (Hz)
    double fs;     // 采样频率 (Hz)
    double alpha;  // 滤波器系数
    double y_prev; // 前一个输出
    double x_prev; // 前一个输入（用于非递归实现）
};

} // namespace ba7lya::dsp
