// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file polyphase_resampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

namespace ba7lya::dsp {

template<typename T>
using vec2d = std::vector<std::vector<T>>;

///
/// @brief 多相重采样器
///
class polyphase_resampler {
public:
    polyphase_resampler(const int up_factor, const int down_factor)
        : L(up_factor)
        , M(down_factor) {
        design_polyphase_filters();
    }

    polyphase_resampler(
        const int up_factor,
        const int down_factor,
        const std::vector<double>& prototypeFilter
    )
        : L(up_factor)
        , M(down_factor)
        , curr_phase_(0) {
        // 创建多相滤波器组
        polyphase_filters = createPolyphaseFilters(prototypeFilter, L, M);

        // 初始化延迟线
        delay_lines_.resize(L);
        for (int i = 0; i < L; ++i) { delay_lines_[i].resize(polyphase_filters[i].size(), 0.0); }
    }

    void design_polyphase_filters() {
        // 设计原型滤波器
        int prototype_order = 128;
        std::vector<double> prototype = designLowPassFilter(prototype_order, 1.0 / std::max(L, M));

        // 分解为多相分量
        int phases = L;
        polyphase_filters.resize(phases);

        for (int phase = 0; phase < phases; phase++) {
            int coeff_count = (prototype_order + phases - phase) / phases;
            polyphase_filters[phase].resize(coeff_count);

            for (int k = 0; k < coeff_count; k++) {
                int idx = phase + k * phases;
                if (idx < prototype.size()) { polyphase_filters[phase][k] = prototype[idx]; }
            }
        }
    }

    /// @brief 设计整合的抗混叠/抗镜像滤波器
    /// @param L 上采样因子
    /// @param M 下采样因子
    /// @param fs_in 输入采样率
    void design_integrated_filter(const int L, const int M, const double fs_in) {
        this->L = L;
        this->M = M;

        // 设计单一滤波器，截止频率 = min(fs_in/2, fs_out/2)
        double fs_out = fs_in * L / M;
        double f_cutoff = std::min(fs_in, fs_out) / 2.0 * 0.9;

        // 设计原型滤波器
        int prototype_order = 128;
        std::vector<double> prototype = design_prototype_filter(f_cutoff, fs_in * L, prototype_order);

        // 分解为LCM(L,M)个多相分量
        int phases = std::lcm(L, M);
        polyphase_filters.resize(phases);

        for (int phase = 0; phase < phases; phase++) {
            int coeff_count = (prototype.size() + phases - 1 - phase) / phases;
            polyphase_filters[phase].resize(coeff_count);

            for (int k = 0; k < coeff_count; k++) {
                int idx = phase + k * phases;
                if (idx < prototype.size()) { polyphase_filters[phase][k] = prototype[idx]; }
            }
        }
    }

    /// @brief 高效多相重采样
    /// @param input 输入信号
    /// @return 重采样后的信号
    std::vector<double> resample(const std::vector<double>& input) {
        int input_size = input.size();
        int output_size = static_cast<int>(std::ceil(input_size * static_cast<double>(L) / M));
        std::vector<double> output(output_size, 0.0);

        for (int n = 0; n < output_size; n++) {
            // 计算输入索引
            int input_block = n * M / L;
            int phase = (n * M) % L;

            // 应用对应的多相滤波器
            const auto& filter = polyphase_filters[phase];

            for (int k = 0; k < filter.size(); k++) {
                int input_idx = input_block - k;
                if (input_idx >= 0 && input_idx < input_size) {
                    output[n] += filter[k] * input[input_idx];
                }
            }
        }

        return output;
    }

    /// @brief 高效有理数重采样
    /// @param input 输入信号
    /// @return 重采样后的信号
    std::vector<double> resample(const std::vector<double>& input) {
        int N = input.size();
        int output_size = std::ceil(N * static_cast<double>(L) / M);
        std::vector<double> output(output_size, 0.0);

        for (int n = 0; n < output_size; n++) {
            int phase = (n * M) % L;                       // 计算相位
            const auto& filter = polyphase_filters[phase]; // 应用对应的多相滤波器
            for (int k = 0; k < filter.size(); k++) {
                int input_idx = n * M / L - k;
                if (input_idx >= 0 && input_idx < N) { output[n] += filter[k] * input[input_idx]; }
            }
        }

        return output;
    }

    /// @brief 单条处理输入信号
    /// @param input 输入信号
    /// @return 重采样后的信号
    double process(const double input) {
        double output = 0.0;

        // 更新所有延迟线
        for (int phase = 0; phase < L; ++phase) {
            // 将输入推入延迟线
            std::vector<double>& delay_line = delay_lines_[phase];
            delay_line.insert(delay_line.begin(), input);
            if (delay_line.size() > polyphase_filters[phase].size()) { delay_line.pop_back(); }
        }

        // 计算当前相位的输出
        if (curr_phase_ < L) {
            const std::vector<double>& filter = polyphase_filters[curr_phase_];
            const std::vector<double>& delay_line = delay_lines_[curr_phase_];
            for (size_t i = 0; i < filter.size() && i < delay_line.size(); ++i) {
                output += filter[i] * delay_line[i];
            }
        }

        // 更新相位
        curr_phase_ += M;
        while (curr_phase_ >= L) { curr_phase_ -= L; }

        return output;
    }

    /// @brief 批量处理输入信号
    /// @param input 输入信号
    /// @return 重采样后的信号
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(static_cast<size_t>(input.size() * L / M));
        for (double sample : input) { output.push_back(process(sample)); }
        return output;
    }

private:
    int L;                           // 上采样因子
    int M;                           // 下采样因子
    int curr_phase_;                 // 当前相位
    vec2d<double> polyphase_filters; // 多相滤波器组
    vec2d<double> delay_lines_;      // 各相位延迟线
};

} // namespace ba7lya::dsp
