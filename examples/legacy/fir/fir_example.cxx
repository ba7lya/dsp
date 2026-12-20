// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file fir_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-14
/// @copyright Copyright (c) 2026
///

#include <cmath>
#include <iostream>
#include <numbers>
#include <vector>

#include "fir.hxx"

using namespace ba7lya::dsp;

int main() {
    // 示例：创建低通滤波器系数（简单的移动平均滤波器）
    std::vector<double> coefs = { 0.2, 0.2, 0.2, 0.2, 0.2 }; // 5抽头移动平均

    // 创建 FIR 滤波器
    fir filter(coefs);

    // 测试信号：正弦波 + 噪声
    std::vector<double> input_signal;
    for (int i = 0; i < 100; ++i) {
        double signal = sin(2 * std::numbers::pi_v<double> * 0.05 * i); // 0.05倍归一化频率
        double noise = 0.5 * (rand() / (double)RAND_MAX - 0.5);
        input_signal.push_back(signal + noise);
    }

    // 处理信号
    std::vector<double> output_signal = filter.process(input_signal);

    // 输出前10个结果
    std::cout << "FIR 滤波器处理结果(前10个样本):\n";
    for (int i = 0; i < 10 && i < output_signal.size(); ++i) {
        std::cout << "输入: " << input_signal[i] << " -> 输出: " << output_signal[i] << std::endl;
    }

    return 0;
}
