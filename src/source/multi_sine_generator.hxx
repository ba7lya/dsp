// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file multi_sine_source.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <vector>

#include "common.hxx"

namespace ba7lya::dsp {

// 多频正弦波（和弦）
class multi_sine_source {
private:
    struct sine_component {
        double frequency;
        double amplitude;
        double phase;
    };

    std::vector<sine_component> components;
    audio_format format;

public:
    multi_sine_source(const audio_format& fmt = audio_format())
        : format(fmt) {}

    void add_component(double freq, double amp, double phase = 0.0) {
        components.push_back({ freq, amp, phase });
    }

    void clear_components() { components.clear(); }

    std::vector<double> generate_wave() {
        std::vector<double> samples(format.get_total_samples(), 0.0);
        double dt = 1.0 / format.sample_rate;

        for (int i = 0; i < format.get_total_samples(); ++i) {
            double t = i * dt;
            double sample = 0.0;

            for (const auto& comp : components) {
                sample += comp.amplitude * sin(pi2 * comp.frequency * t + comp.phase);
            }

            // 归一化防止削波
            double totalAmp = 0.0;
            for (const auto& comp : components) { totalAmp += comp.amplitude; }

            if (totalAmp > 1.0) { sample /= totalAmp; }

            samples[i] = sample;
        }

        return samples;
    }
};

} // namespace ba7lya::dsp
