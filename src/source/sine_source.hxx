// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file sine_source.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include "wave_generator.hxx"

namespace ba7lya::dsp {

///
/// @brief Sine-wave source
///
class sine_source {
public:
    //! Constructor. Set frequency, mean, amplitude, and start phase
    sine_source(double freq, double mean = 0.0, double ampl = 1.0, double inphase = 0.0);

    //! Return a single sample
    double operator()() { return sample(); }

    //! Get a sample vector.
    vec operator()(int n);
    //! Get a sample matrix.
    mat operator()(int h, int w);

private:
    double sample();
    double m, A, theta, dtheta;
};

sine_source::sine_source(double freq, double mean, double ampl, double inphase) {
    A = ampl;
    m = mean;
    theta = inphase;
    dtheta = 2.0 * pi * freq;
}

double sine_source::sample() {
    double samp = m + A * sin(theta);
    theta += dtheta;
    if (theta >= 2.0 * pi) { theta -= 2.0 * pi; }
    return samp;
}

vec sine_source::operator()(int n) {
    vec v(n);
    for (int i = 0; i < n; i++) { v(i) = sample(); }
    return v;
}

mat sine_source::operator()(int h, int w) {
    mat mm(h, w);
    int i, j;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) { mm(i, j) = sample(); }
    }
    return mm;
}

///
/// @brief 正弦波发生器
///
class sine_source : public wave_generator {
public:
    sine_source(double freq = 440.0, double amp = 0.5, double ph = 0.0)
        : wave_generator(freq, amp, ph) {}

    void set_modulation(double depth, double modFreq) {
        modulationDepth = depth;
        modulationFreq = modFreq;
    }

    double generate_sample(double time) override {
        // 计算基波相位
        double basePhase = pi2 * freq * time + phase;

        // 添加频率调制
        if (modulationDepth > 0 && modulationFreq > 0) {
            basePhase += modulationDepth * sin(pi2 * modulationFreq * time);
        }

        return amplitude * sin(basePhase);
    }

    // 生成带谐波的正弦波
    std::vector<double> generate_with_harmonics(const std::vector<double>& harmonicAmps) {
        std::vector<double> samples(format.get_total_samples());
        double dt = 1.0 / format.sample_rate;

        for (int i = 0; i < format.get_total_samples(); ++i) {
            double t = i * dt;
            double sample = 0.0;

            // 基波
            sample += amplitude * sin(pi2 * freq * t + phase);

            // 谐波
            for (size_t h = 0; h < harmonicAmps.size(); ++h) {
                double harmonicFreq = freq * (h + 2); // 从二次谐波开始
                sample += harmonicAmps[h] * sin(pi2 * harmonicFreq * t + phase);
            }

            // 限制幅度
            samples[i] = std::clamp(sample, -1.0, 1.0);
        }

        return samples;
    }

private:
    double modulationDepth = 0.0; // 调频深度
    double modulationFreq = 0.0;  // 调频频率
};

} // namespace ba7lya::dsp
