// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file window_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#include <iostream>
#include <numbers>

#include "window.hxx"
#include "window_analyzer.hxx"
#include "window_factory.hxx"

void example_usage() {
    using namespace ba7lya::dsp;

    // 1. 创建窗函数
    auto hann = window_factory::create(window_type::HANNING);
    auto kaiser = window_factory::create(window_type::KAISER);

    // 2. 生成窗系数
    int N = 1024;
    std::vector<double> hanning_window = hann->generate(N);
    std::vector<double> kaiser_window = kaiser->generate(N);

    // 3. 应用窗函数
    std::vector<double> signal(N, 1.0); // 测试信号
    hann->apply(signal);                // 应用汉宁窗

    // 4. 分析窗特性
    auto chars = window_analyzer::analyze(*hann, N);
    std::cout << "汉宁窗特性:" << std::endl;
    std::cout << "  相干增益: " << chars.coherent_gain << std::endl;
    std::cout << "  ENBW: " << chars.enbw << std::endl;
    std::cout << "  旁瓣衰减: " << chars.sidelobe_atten << " dB" << std::endl;

    // 5. 比较多个窗
    std::vector<window_type> windows = { window_type::RECTANGULAR,
                                         window_type::HANNING,
                                         window_type::HAMMING,
                                         window_type::BLACKMAN_HARRIS };

    auto comparison = window_analyzer::compare_windows(windows, N);
    window_analyzer::print_comparison_table(comparison);

    // 6. 自适应窗
    adaptive_window w(window_type::KAISER);
    std::vector<double> test_signal(N);
    constexpr double pi = std::numbers::pi_v<double>;
    for (int i = 0; i < N; i++) {
        test_signal[i] = std::sin(2 * pi * 0.1 * i) + 0.1 * std::sin(2 * pi * 0.3 * i);
    }

    w.apply(test_signal);

    // 7. 推荐窗函数
    auto recommended = window_analyzer::recommend_window(3.0, 60.0, 2.0);

    std::cout << "推荐窗函数: " << window_factory::window_names()[recommended] << std::endl;
}
