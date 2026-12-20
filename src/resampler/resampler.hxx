// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file resampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#include "filter/anti_alias_filter.hxx"
#include "filter/anti_imaging_filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 重采样常见错误
///
enum class common_resampling_mistakes {
    NO_ANTI_ALIAS_FILTER,      // 下采样前无抗混叠滤波
    NO_ANTI_IMAGING_FILTER,    // 上采样后无抗镜像滤波
    INCORRECT_CUTOFF_FREQ,     // 截止频率设置错误
    INSUFFICIENT_FILTER_ORDER, // 滤波器阶数不足
    PHASE_DISTORTION,          // 相位失真
    ROUNDING_ERRORS,           // 舍入误差累积
    BUFFER_UNDERFLOW           // 缓冲区不足
};

///
/// @brief 重采样最佳实践
///
class resampling_best_practices {
public:
    static std::vector<std::string> practices() {
        return { "1. 始终在下采样前进行抗混叠滤波",
                 "2. 始终在上采样后进行抗镜像滤波",
                 "3. 截止频率设为 min(fs1, fs2)/2 x 0.8-0.9",
                 "4. 大比例重采样使用多级实现",
                 "5. 保持足够的滤波器阶数(滤波器阶数通常>64或满足60dB衰减)",
                 "6. 使用线性相位滤波器避免相位失真",
                 "7. 使用多相滤波器提高效率",
                 "8. 在频域(频谱分析)验证滤波器性能(无混叠/镜像)",
                 "9. 测试正弦波确保无失真" };
    }

    static void print_checklist() {
        std::cout << "重采样检查清单：" << std::endl;
        for (const auto& practice : practices()) { std::cout << "* " << practice << std::endl; }
    }
};

///
/// @brief 重采样质量指标
///
struct resampler_metrics {
    double SNR;                // 信噪比 (dB)，越高越好
    double THD;                // 总谐波失真 (%)，越低越好
    double ENBW;               // 等效噪声带宽
    double aliasing_rejection; // 混叠抑制 (dB)
    double aliasing_power;     // 混叠功率比
    double phase_error;        // 相位误差 (度)
};

///
/// @brief 重采样质量指标
///
class resampling_quality {
public:
    // 评估重采样质量
    resampler_metrics evaluate(
        const std::vector<double>& original,
        const std::vector<double>& resampled,
        double original_fs,
        double new_fs
    ) {
        resampler_metrics metrics;
        metrics.SNR = calculate_snr(original, resampled);             // 1. 计算信噪比
        metrics.aliasing_power = calc_alias_pwr(resampled, new_fs);  // 2. 检查混叠
        metrics.phase_error = calc_phase_error(original, resampled); // 3. 计算相位失真
        return metrics;
    }

    // 评估重采样质量
    resampler_metrics evaluate(
        const std::vector<double>& original,
        const std::vector<double>& resampled,
        double original_fs,
        double new_fs
    ) {
        resampler_metrics metrics;
        std::vector<double> original_resampled
            = resample_to_match(original, original_fs, new_fs); // 1. 重新采样到相同长度进行比较
        metrics.SNR = calc_snr(original_resampled, resampled);  // 2. 计算信噪比
        metrics.THD = calc_thd(resampled, new_fs);              // 3. 计算失真
        metrics.aliasing_rejection = calc_alias_rejection(resampled, new_fs); // 4. 计算混叠抑制
        return metrics;
    }

    bool is_quality_acceptable(const resampler_metrics& scores) {
        return scores.SNR > 60.0 &&             // 信噪比 > 60dB
               scores.THD < 0.1 &&              // 谐波失真 < 0.1%
               scores.aliasing_power < 0.001 && // 混叠功率 < 0.1%
               scores.phase_error < 1.0;        // 相位误差 < 1度
    }

private:
    double calculate_snr(const std::vector<double>& reference, const std::vector<double>& signal) {
        int n = std::min(reference.size(), signal.size());
        double signal_power = 0.0;
        double noise_power = 0.0;

        for (int i = 0; i < n; i++) {
            signal_power += reference[i] * reference[i];
            double error = signal[i] - reference[i];
            noise_power += error * error;
        }

        if (noise_power < 1e-10) {
            return 100.0; // 无穷大
        }

        return 10.0 * log10(signal_power / noise_power);
    }

    double calculate_thd(const std::vector<double>& signal, double fs) {
        // 计算基波和谐波功率
        auto spectrum = compute_spectrum(signal);

        double fundamental_power = 0.0;
        double harmonic_power = 0.0;

        // 简化的THD计算
        for (int i = 0; i < spectrum.size() / 2; i++) {
            if (i == 1) { // 假设基波在bin 1
                fundamental_power = spectrum[i] * spectrum[i];
            }
            else if (i > 1 && i < 20) { // 前20个谐波
                harmonic_power += spectrum[i] * spectrum[i];
            }
        }

        return sqrt(harmonic_power / fundamental_power) * 100.0;
    }
};

///
/// @brief 重采样问题求解器
///
class resampling_problem_solver {
public:
    enum class problem_type {
        ALIASING_DETECTED,        // 检测到混叠
        IMAGING_DETECTED,         // 检测到镜像
        PHASE_DISTORTION,         // 相位失真
        EXCESSIVE_RIPPLE,         // 过度纹波
        INSUFFICIENT_ATTENUATION, // 衰减不足
        COMPUTATIONAL_OVERLOAD    // 计算过载
    };

    struct solution {
        std::string description;
        std::vector<std::string> steps;
    };

    solution solve(problem_type problem, double fs_in, double fs_out) {
        switch (problem) {
        case problem_type::ALIASING_DETECTED:
            return {
                "混叠问题解决方案",
                { "1. 增加抗混叠滤波器阶数",
                  "2. 降低截止频率(安全系数0.8)", "3. 使用更陡峭的滤波器（椭圆/切比雪夫）",
                  "4. 采用多级下采样", std::format("5. 确保截止频率 <= {:.1f} Hz", fs_out / 2 * 0.9) }
            };

        case problem_type::IMAGING_DETECTED:
            return {
                "镜像问题解决方案",
                { "1. 增加抗镜像滤波器阶数",
                  "2. 使用凯泽窗控制旁瓣", "3. 实现多相滤波器提高效率",
                  "4. 采用多级上采样", std::format("5. 确保截止频率 <= {:.1f} Hz", fs_in / 2 * 0.9) }
            };
        }

        return { "通用方案", { "重新设计滤波器参数" } };
    }
};

///
/// @brief 重采样器
///
class resampler {
public:
    /// @brief 构造函数
    /// @param fs_in 输入采样率
    /// @param fs_out 输出采样率
    resampler(const double fs_in, const double fs_out)
        : L(calculateUpFactor(fs_in, fs_out))
        , M(calculateDownFactor(fs_in, fs_out))
        , anti_alias(fs_in, fs_in * L / M)  // 抗混叠截止频率设为 fs_in * L / M
        , anti_imaging(fs_in, fs_in * L, L) // 抗镜像截止频率设为 fs_in * L
    {
        std::cout << "重采样比: L=" << L << ", M=" << M << std::endl;
        std::cout << "抗混叠截止: " << anti_alias.cutoff() << " Hz" << std::endl;
        std::cout << "抗镜像截止: " << anti_imaging.cutoff() << " Hz" << std::endl;
    }

    std::vector<double> resample(const std::vector<double>& input) {
        std::vector<double> upsampled = upsample_with_imaging_filter(input); // 上采样 + 抗镜像滤波
        std::vector<double> anti_aliased = anti_alias.apply(upsampled);   // 步骤2: 抗混叠滤波
        std::vector<double> downsampled = downsample(anti_aliased, M);    // 步骤3: 下采样
        return downsampled;
    }

private:
    std::vector<double> upsample_with_imaging_filter(const std::vector<double>& input) {
        std::vector<double> upsampled = insert_zeros(input, L);              // 1. 零值插值
        auto polyphase_filters = anti_imaging.design_polyphase_filters(128); // 2. 获取多相滤波器
        return apply_polyphase_filter(upsampled, polyphase_filters, L);      // 3. 进行多相滤波
    }

private:
    int L, M; // 上采样/下采样因子
    anti_alias_filter anti_alias;
    anti_imaging_filter anti_imaging;
};

} // namespace ba7lya::dsp
