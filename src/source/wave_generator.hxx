// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file wave_generator.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include "common.hxx"

namespace ba7lya::dsp {

///
/// @brief 波形发生器基类
///
class wave_generator {
public:
    wave_generator(double freq = 440.0, double amp = 0.5, double phase = 0.0)
        : freq(freq)
        , amplitude(amp)
        , phase(phase) {}

    virtual ~wave_generator() = default;

    // 设置参数
    void set_frequency(double freq) { this->freq = freq; }

    void set_amplitude(double amp) { amplitude = std::clamp(amp, 0.0, 1.0); }

    void set_phase(double ph) { phase = std::fmod(ph, pi2); }

    void set_format(const audio_format& fmt) { format = fmt; }

    // 生成单个样本
    virtual double generate_sample(double time) = 0;

    // 生成完整波形
    std::vector<double> generate_wave() {
        std::vector<double> samples(format.get_total_samples());
        double dt = 1.0 / format.sample_rate;

        for (int i = 0; i < format.get_total_samples(); ++i) {
            double t = i * dt;
            samples[i] = generate_sample(t);
        }

        return samples;
    }

    // 生成立体声波形
    std::vector<std::pair<double, double>> generate_stereo_wave() {
        std::vector<std::pair<double, double>> samples(format.get_total_samples());
        double dt = 1.0 / format.sample_rate;

        for (int i = 0; i < format.get_total_samples(); ++i) {
            double t = i * dt;
            double sample = generate_sample(t);
            samples[i] = std::make_pair(sample, sample); // 左右声道相同
        }

        return samples;
    }

protected:
    double freq;         // 频率 (Hz)
    double amplitude;    // 幅度 (0.0 - 1.0)
    double phase;        // 相位 (弧度)
    audio_format format; // 音频格式
};

} // namespace ba7lya::dsp
