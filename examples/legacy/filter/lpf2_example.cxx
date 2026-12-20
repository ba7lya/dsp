// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file lpf_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

#include "lpf2.hxx"

using namespace ba7lya::dsp;

// 生成测试信号
std::vector<double> generate_test_signal(double fs, double duration) {
    int N = static_cast<int>(fs * duration);
    std::vector<double> signal(N);

    // 低频信号
    double f_low = 100.0; // 100 Hz
    double A_low = 1.0;

    // 高频噪声
    double f_high = 5000.0; // 5000 Hz
    double A_high = 0.3;

    for (int i = 0; i < N; i++) {
        double t = i / fs;
        signal[i] = A_low * sin(2.0 * PI * f_low * t) + A_high * sin(2.0 * PI * f_high * t);
    }

    return signal;
}

// 保存信号到CSV文件
void save_to_csv(const std::vector<double>& signal, const std::string& filename, double fs) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "无法创建文件: " << filename << std::endl;
        return;
    }

    file << "时间(秒),振幅" << std::endl;
    for (size_t i = 0; i < signal.size(); i += 10) { // 降采样保存
        double t = i / fs;
        file << t << "," << signal[i] << std::endl;
    }

    file.close();
    std::cout << "文件已保存: " << filename << std::endl;
}

// 测试函数
void test_low_pass_filter() {
    std::cout << "=== 简单低通滤波器测试 ===" << std::endl;

    // 参数设置
    double fs = 44100.0;   // 采样率
    double duration = 1.0; // 信号时长
    double cutoff = 500.0; // 截止频率 500Hz

    // 生成测试信号
    std::cout << "生成测试信号..." << std::endl;
    auto signal = generate_test_signal(fs, duration);
    save_to_csv(signal, "原始信号.csv", fs);

    // 创建滤波器
    std::cout << "创建低通滤波器 (截止频率: " << cutoff << " Hz)..." << std::endl;
    lpf filter(cutoff, fs);

    // 处理信号
    std::cout << "滤波处理中..." << std::endl;
    auto filtered = filter.process_signal(signal);
    save_to_csv(filtered, "滤波后信号.csv", fs);

    // 显示滤波器信息
    std::cout << "\n滤波器参数:" << std::endl;
    std::cout << "  滤波器系数 α = " << filter.get_alpha() << std::endl;
    std::cout << "  实际截止频率 = " << filter.get_actual_cutoff() << " Hz" << std::endl;

    // 计算频率响应
    std::cout << "\n频率响应 (幅度):" << std::endl;
    std::cout << "  0 Hz: " << filter.frequency_response(0) << std::endl;
    std::cout << "  100 Hz: " << filter.frequency_response(100) << std::endl;
    std::cout << "  500 Hz: " << filter.frequency_response(500) << std::endl;
    std::cout << "  1000 Hz: " << filter.frequency_response(1000) << std::endl;
    std::cout << "  5000 Hz: " << filter.frequency_response(5000) << std::endl;
    std::cout << "  22050 Hz: " << filter.frequency_response(22050) << std::endl;

    // 保存频率响应
    std::ofstream freqFile("频率响应.csv");
    if (freqFile.is_open()) {
        freqFile << "频率(Hz),幅度" << std::endl;
        for (int f = 0; f <= 10000; f += 100) {
            freqFile << f << "," << filter.frequency_response(f) << std::endl;
        }
        freqFile.close();
        std::cout << "\n频率响应已保存到: 频率响应.csv" << std::endl;
    }
}

int main() {
    test_low_pass_filter();
    return 0;
}
