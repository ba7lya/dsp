// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file window_analyzer.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <map>
#include <memory>
#include <vector>

#include "window.hxx"
#include "window_factory.hxx"

namespace ba7lya::dsp {

// 频谱可视化数据
struct spectrum_data {
    std::vector<double> freqs;
    std::vector<double> magnitude_db;
    double sampling_rate = 1.0;
};

///
/// @brief 窗函数分析器
///
class window_analyzer {
public:
    // 分析单个窗函数
    static window_metrics analyze(const window& window, int size = 1024, bool symmetric = true);

    // 比较多个窗函数
    static std::map<window_type, window_metrics> compare_windows(
        const std::vector<window_type>& windows,
        int size = 1024,
        bool symmetric = true
    );

    // 生成性能对比表
    static void print_comparison_table(const std::map<window_type, window_metrics>& results);

    static spectrum_data get_spectrum_data(
        const window& window,
        int size = 1024,
        bool symmetric = true,
        int nfft = 4096,
        double fs = 1.0
    );

    // 窗函数选择助手
    static window_type recommend_window(
        double mainlobe_width_req,       // 主瓣宽度要求
        double sidelobe_attenuation_req, // 旁瓣衰减要求
        double enbw_limit                // ENBW限制
    );

    void add_window(window_type type) { windows_.push_back(window_factory::create(type)); }

    // 应用多个窗并返回结果
    std::vector<std::vector<double>> apply_windows(const std::vector<double>& signal) {
        std::vector<std::vector<double>> results;
        results.reserve(windows_.size());
        for (const auto& window : windows_) {
            std::vector<double> windowed = signal;
            window->apply(windowed);
            results.push_back(std::move(windowed));
        }
        return results;
    }

    // 频谱平均（减少方差）
    std::vector<double> averaged_spectrum(const std::vector<double>& signal, int nfft = 1024) {
        auto windowed_signals = apply_windows(signal);
        std::vector<double> avg_spectrum(nfft / 2 + 1, 0.0);
        for (const auto& ws : windowed_signals) {
            auto spectrum = compute_spectrum(ws, nfft);
            for (size_t i = 0; i < spectrum.size(); i++) { avg_spectrum[i] += spectrum[i]; }
        }
        for (auto& val : avg_spectrum) { val /= windowed_signals.size(); }
        return avg_spectrum;
    }

private:
    static double calc_mainlobe_width(const std::vector<double>& spectrum);
    static double calc_sidelobe_attenuation(const std::vector<double>& spectrum);
    static double calc_peak_sidelobe_level(const std::vector<double>& spectrum);
    static double calc_asymptotic_decay(const std::vector<double>& spectrum);

    std::vector<std::unique_ptr<window>> windows_;
};

} // namespace ba7lya::dsp
