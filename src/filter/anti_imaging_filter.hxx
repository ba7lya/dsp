// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file anti_imaging_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 抗镜像滤波器
///
class anti_imaging_filter {
public:
    anti_imaging_filter(double fs_old, double fs_new, int up_factor)
        : f_s_old(fs_old)
        , f_s_new(fs_new)
        , L(up_factor) {
        // 截止频率 = 原奈奎斯特频率
        f_cutoff = f_s_old / 2.0 * 0.9; // 90%安全余量
    }

    anti_imaging_filter(double f_s_old) {
        passband_edge = f_s_old / 2.0 * 0.8;
        stopband_edge = f_s_old * 1.5; // 需要抑制第一镜像
        passband_ripple = 0.05;        // 更严格的通带
        stopband_atten = 80.0;         // 更高衰减
        min_order = 128;               // 更高阶数
    }

    // 设计多相滤波器（高效实现）
    std::vector<std::vector<double>> design_polyphase_filters(int prototype_order) {
        // 1. 设计原型低通滤波器
        std::vector<double> prototype = design_prototype_filter(prototype_order);

        // 2. 分解为L个多相分量
        std::vector<std::vector<double>> polyphase_filters(L);

        for (int phase = 0; phase < L; phase++) {
            int coeff_count = (prototype.size() + L - 1 - phase) / L;
            polyphase_filters[phase].resize(coeff_count);

            for (int k = 0; k < coeff_count; k++) {
                int idx = phase + k * L;
                if (idx < prototype.size()) { polyphase_filters[phase][k] = prototype[idx]; }
            }
        }

        return polyphase_filters;
    }

private:
    std::vector<double> design_prototype_filter(int order) {
        double omega_c = 2.0 * std::numbers::pi_v<double> * f_cutoff / (f_s_old * L);
        std::vector<double> coeffs(order + 1);

        for (int n = 0; n <= order; n++) {
            double n_centered = n - order / 2.0;

            if (fabs(n_centered) < 1e-10) { coeffs[n] = omega_c / std::numbers::pi_v<double>; }
            else {
                coeffs[n] = sin(omega_c * n_centered) / (std::numbers::pi_v<double> * n_centered);
            }

            // 凯泽窗（控制旁瓣）
            double beta = 8.0; // 形状参数
            double i0_beta = std::cyl_bessel_i(0, beta);
            double arg = beta * std::sqrt(1.0 - std::pow(2.0 * n / order - 1.0, 2));
            double window = std::cyl_bessel_i(0, arg) / i0_beta;

            coeffs[n] *= window;
        }

        return coeffs;
    }

private:
    double f_s_old;  // 原采样率
    double f_s_new;  // 新采样率
    int L;           // 上采样因子
    double f_cutoff; // 截止频率

    double passband_edge;
    double stopband_edge;
    double passband_ripple;
    double stopband_atten;
    int min_order;
};

} // namespace ba7lya::dsp
