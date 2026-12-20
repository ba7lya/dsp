// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file iir_example.cxx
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

#include "iir.hxx"

using namespace ba7lya::dsp;

int main() {
    // 示例 1：创建二阶低通滤波器
    double sample_rate = 1000.0; // 1 kHz
    double cutoff = 100.0;       // 100 Hz

    // 设计一个 100Hz 截止频率的低通滤波器
    iir lowpass = iir_filter_design::design_low_pass(cutoff, sample_rate, 2);

    // 测试信号：低频正弦波 + 高频噪声
    std::vector<double> inputSignal;
    for (int i = 0; i < 200; ++i) {
        double t = i / sample_rate;
        double signal = sin(2 * std::numbers::pi_v<double> * 50 * t);       // 50Hz 信号
        double noise = 0.3 * sin(2 * std::numbers::pi_v<double> * 300 * t); // 300Hz 噪声
        inputSignal.push_back(signal + noise);
    }

    // 处理信号
    std::vector<double> outputSignal = lowpass.process(inputSignal);

    // 输出结果
    std::cout << "IIR 低通滤波器处理结果:\n";
    std::cout << "滤波前 RMS: ";
    double rms_input = 0.0;
    for (double val : inputSignal) { rms_input += val * val; }
    rms_input = sqrt(rms_input / inputSignal.size());
    std::cout << rms_input << std::endl;

    std::cout << "滤波后 RMS: ";
    double rms_output = 0.0;
    for (double val : outputSignal) { rms_output += val * val; }
    rms_output = sqrt(rms_output / outputSignal.size());
    std::cout << rms_output << std::endl;

    // 示例 2：使用双二阶滤波器
    // 设计一个峰值滤波器
    double centerFreq = 1000.0;
    double q = 2.0;
    double gainDB = 6.0;

    // 这里可以添加峰值滤波器设计代码
    // 由于系数计算较复杂，省略具体实现

    return 0;
}
