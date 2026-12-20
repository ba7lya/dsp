// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file stft_resampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

// 基于STFT的重采样
class stft_resampler {
private:
    int window_size;
    int hop_size;
    int fft_size;

public:
    stft_resampler(int win_size = 1024, int hop = 256)
        : window_size(win_size)
        , hop_size(hop)
        , fft_size(win_size) {}

    // 相位声码器风格重采样
    vector<double> phase_vocoder_resample(const vector<double>& input, double factor) {
        // 1. 计算STFT
        auto stft_result = compute_stft(input);
        const auto& magnitudes = stft_result.first;
        const auto& phases = stft_result.second;

        // 2. 调整时标
        int new_frames = static_cast<int>(magnitudes.size() * factor);
        vector<vector<double>> new_magnitudes(new_frames);
        vector<vector<double>> new_phases(new_frames);

        // 相位累积
        vector<double> phase_accum(fft_size / 2 + 1, 0.0);

        for (int t = 0; t < new_frames; t++) {
            double src_time = t / factor;
            int src_frame0 = static_cast<int>(floor(src_time));
            int src_frame1 = min(src_frame0 + 1, static_cast<int>(magnitudes.size()) - 1);
            double alpha = src_time - src_frame0;

            // 幅度插值
            for (int f = 0; f <= fft_size / 2; f++) {
                // 线性插值幅度
                double mag0 = (src_frame0 < magnitudes.size()) ? magnitudes[src_frame0][f] : 0;
                double mag1 = (src_frame1 < magnitudes.size()) ? magnitudes[src_frame1][f] : 0;
                new_magnitudes[t].push_back(mag0 * (1 - alpha) + mag1 * alpha);

                // 相位处理
                double phase0 = (src_frame0 < phases.size()) ? phases[src_frame0][f] : 0;
                double phase1 = (src_frame1 < phases.size()) ? phases[src_frame1][f] : 0;

                // 相位展开和累积
                double phase_diff = phase1 - phase0;
                while (phase_diff > M_PI) { phase_diff -= 2 * M_PI; }
                while (phase_diff < -M_PI) { phase_diff += 2 * M_PI; }

                phase_accum[f] += phase_diff * factor;
                new_phases[t].push_back(phase_accum[f]);
            }
        }

        // 3. 逆STFT
        return computeInverseSTFT(new_magnitudes, new_phases, factor);
    }

private:
    pair<vector<vector<double>>, vector<vector<double>>> compute_stft(const vector<double>& signal) {
        // 实现STFT计算
        vector<vector<double>> magnitudes;
        vector<vector<double>> phases;

        int num_frames = (signal.size() - window_size) / hop_size + 1;

        for (int frame = 0; frame < num_frames; frame++) {
            vector<complex<double>> frame_data(window_size);

            // 加窗
            for (int i = 0; i < window_size; i++) {
                int idx = frame * hop_size + i;
                double window = 0.5 - 0.5 * cos(2 * M_PI * i / (window_size - 1));
                frame_data[i] = (idx < signal.size()) ? signal[idx] * window : 0.0;
            }

            // FFT
            vector<complex<double>> spectrum = fft(frame_data);

            // 提取幅度和相位
            vector<double> mag(fft_size / 2 + 1);
            vector<double> phase(fft_size / 2 + 1);

            for (int f = 0; f <= fft_size / 2; f++) {
                mag[f] = abs(spectrum[f]);
                phase[f] = arg(spectrum[f]);
            }

            magnitudes.push_back(mag);
            phases.push_back(phase);
        }

        return { magnitudes, phases };
    }
};

} // namespace ba7lya::dsp
