// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#pragma once

#include "spectrum_analyzer.hxx"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fftw3.h>
#include <fstream>
#include <iomanip>
#include <numeric>
#include <random>
#include <sstream>

#ifdef USE_CUDA
#include <cufft.h>
#endif

namespace ba7lya::dsp {

spectrum_analyzer::spectrum_analyzer(const spectrum_config& config)
    : config_(config) {
    if (!config_.validate()) { throw std::invalid_argument("Invalid spectrum configuration"); }

    initialize();
}

spectrum_analyzer::~spectrum_analyzer() {
    stop_realtime();
    cleanup();
}

void spectrum_analyzer::initialize() {
    // 初始化FFTW
    initialize_fftw();

    // 初始化窗函数
    initialize_windows();

    // 设计包络分析滤波器
    design_envelope_filters();

    // 预热
    warmup();
}

void spectrum_analyzer::initialize_fftw() {
    // 分配内存
    fftw_input_ = static_cast<double*>(fftw_malloc(sizeof(double) * config_.fft_size));
    fftw_output_
        = static_cast<fftw_complex*>(fftw_malloc(sizeof(fftw_complex) * (config_.fft_size / 2 + 1))
        );

    if (!fftw_input_ || !fftw_output_) {
        throw std::runtime_error("FFTW memory allocation failed");
    }

    // 创建计划
    fftw_plan plan
        = fftw_plan_dft_r2c_1d(config_.fft_size, fftw_input_, fftw_output_, FFTW_MEASURE);

    if (!plan) { throw std::runtime_error("FFTW plan creation failed"); }

    fft_plan_.reset(plan);

    // 创建IFFT计划
    fftw_plan ifft_plan
        = fftw_plan_dft_c2r_1d(config_.fft_size, fftw_output_, fftw_input_, FFTW_MEASURE);

    ifft_plan_.reset(ifft_plan);

    // 设置多线程
    if (config_.num_threads > 0) {
        fftw_init_threads();
        fftw_plan_with_nthreads(config_.num_threads);
    }
}

void spectrum_analyzer::initialize_windows() {
    // 创建分析窗
    analysis_window_ = create_window(config_.window_type, config_.fft_size, config_.window_param);

    // 计算窗修正因子
    window_correction_factor_
        = calculate_window_correction(analysis_window_, config_.overlap_ratio);

    // 重叠修正因子
    overlap_correction_factor_ = 1.0 / sqrt(1.0 / config_.overlap_ratio);
}

void spectrum_analyzer::cleanup() {
    if (fftw_input_) { fftw_free(fftw_input_); }
    if (fftw_output_) { fftw_free(fftw_output_); }

    fft_plan_.reset();
    ifft_plan_.reset();

    if (config_.num_threads > 0) { fftw_cleanup_threads(); }
    fftw_cleanup();
}

void spectrum_analyzer::warmup(size_t num_iterations) {
    std::vector<double> dummy_data(config_.fft_size, 0.0);
    for (size_t i = 0; i < num_iterations; ++i) { compute_fft(dummy_data, "warmup"); }
}

// ==================== 核心FFT计算 ====================

chart_spectrum_data spectrum_analyzer::compute_fft(
    const std::vector<double>& time_data,
    const std::string& label
) {
    if (time_data.size() < config_.fft_size) {
        throw std::invalid_argument("Input data too short for FFT size");
    }

    auto start_time = std::chrono::high_resolution_clock::now();

    // 准备输入数据
    size_t copy_size = std::min(time_data.size(), static_cast<size_t>(config_.fft_size));
    std::memcpy(fftw_input_, time_data.data(), sizeof(double) * copy_size);

    // 补零
    if (copy_size < config_.fft_size) {
        std::memset(fftw_input_ + copy_size, 0, sizeof(double) * (config_.fft_size - copy_size));
    }

    // 预处理
    if (config_.detrend) { remove_dc_and_trend(fftw_input_, config_.fft_size); }

    if (config_.remove_dc) {
        // 简单去除直流
        double sum = 0.0;
        for (uint32_t i = 0; i < config_.fft_size; ++i) { sum += fftw_input_[i]; }
        double mean = sum / config_.fft_size;
        for (uint32_t i = 0; i < config_.fft_size; ++i) { fftw_input_[i] -= mean; }
    }

    // 加窗
    apply_window(fftw_input_, config_.fft_size);

    // 执行FFT
    fftw_execute(fft_plan_.get());

    // 准备输出
    size_t output_size = config_.fft_size / 2 + 1;
    std::vector<std::complex<double>> spectrum(output_size);

    // 复制并缩放结果
    double scale = 1.0;
    if (config_.compensate_window) { scale /= (window_correction_factor_ * config_.fft_size); }
    else { scale /= config_.fft_size; }

    for (size_t i = 0; i < output_size; ++i) {
        spectrum[i] = std::complex<double>(fftw_output_[i][0] * scale, fftw_output_[i][1] * scale);
    }

    // 更新统计
    auto end_time = std::chrono::high_resolution_clock::now();
    double process_time = std::chrono::duration<double, std::micro>(end_time - start_time).count();

    {
        std::lock_guard<std::mutex> lock(stats_mutex_);
        stats_.avg_fft_time_us = (stats_.avg_fft_time_us * stats_.ffts_computed + process_time)
                               / (stats_.ffts_computed + 1);
        stats_.max_fft_time_us = std::max(stats_.max_fft_time_us, process_time);
        stats_.ffts_computed++;
    }

    return chart_spectrum_data(spectrum, config_.sampling_rate, config_.fft_size, label);
}

void spectrum_analyzer::remove_dc_and_trend(double* data, size_t size) {
    if (size < 2) { return; }

    // 计算最小二乘线性拟合
    double sum_x = 0.0, sum_y = 0.0, sum_xy = 0.0, sum_xx = 0.0;
    for (size_t i = 0; i < size; ++i) {
        double x = static_cast<double>(i);
        double y = data[i];
        sum_x += x;
        sum_y += y;
        sum_xy += x * y;
        sum_xx += x * x;
    }

    double n = static_cast<double>(size);
    double det = n * sum_xx - sum_x * sum_x;

    if (std::abs(det) > 1e-12) {
        double a = (n * sum_xy - sum_x * sum_y) / det; // 斜率
        double b = (sum_y - a * sum_x) / n;            // 截距

        // 去除趋势
        for (size_t i = 0; i < size; ++i) { data[i] -= (a * i + b); }
    }
}

void spectrum_analyzer::apply_window(double* data, size_t size) {
    if (analysis_window_.size() != size) { throw std::runtime_error("Window size mismatch"); }

    for (size_t i = 0; i < size; ++i) { data[i] *= analysis_window_[i]; }
}

// ==================== 轴承诊断专用 ====================

chart_spectrum_data spectrum_analyzer::compute_envelope_spectrum(
    const std::vector<double>& vibration,
    const Bearing& bearing,
    double rpm
) {
    if (!config_.enable_envelope) { throw std::runtime_error("Envelope analysis is disabled"); }

    // 1. 带通滤波（提取共振频带）
    std::vector<double> bandpassed
        = bandpass_filter(vibration, config_.envelope_freq_low, config_.envelope_freq_high);

    // 2. 希尔伯特变换提取包络
    std::vector<double> envelope
        = extract_envelope(bandpassed, config_.envelope_freq_low, config_.envelope_freq_high);

    // 3. 计算包络的频谱
    spectrum_config env_config = config_;
    env_config.fft_size = config_.envelope_fft_size;
    env_config.sampling_rate = config_.sampling_rate; // 包络信号的采样率不变

    spectrum_analyzer env_analyzer(env_config);
    chart_spectrum_data envelope_spectrum = env_analyzer.compute_power_spectrum(envelope);

    // 4. 标记轴承故障频率
    double fr = rpm / 60.0;
    double bpfo = bearing.calculate_bpfo(fr);
    double bpfi = bearing.calculate_bpfi(fr);
    double bsf = bearing.calculate_bsf(fr);
    double ftf = bearing.calculate_ftf(fr);

    // 可以在返回的数据结构中包含这些频率标记
    // 这里简化处理，实际中可以添加元数据

    return envelope_spectrum;
}

std::vector<double> spectrum_analyzer::extract_envelope(
    const std::vector<double>& signal,
    double f_low,
    double f_high
) {
    // 使用希尔伯特变换提取包络
    size_t n = signal.size();
    std::vector<double> envelope(n);

    // 简化实现：使用绝对值+低通滤波
    std::vector<double> abs_signal(n);
    for (size_t i = 0; i < n; ++i) { abs_signal[i] = std::abs(signal[i]); }

    // 低通滤波（截止频率设为轴承最高故障频率的2-3倍）
    double cutoff_freq = 1000.0; // 可根据需要调整
    // 这里简化，实际应该实现低通滤波

    // 使用移动平均作为简单低通
    size_t window_size = static_cast<size_t>(config_.sampling_rate / cutoff_freq);
    if (window_size < 3) { window_size = 3; }
    if (window_size > n) { window_size = n; }

    for (size_t i = 0; i < n; ++i) {
        size_t start = (i > window_size / 2) ? i - window_size / 2 : 0;
        size_t end = std::min(start + window_size, n);
        double sum = 0.0;
        for (size_t j = start; j < end; ++j) { sum += abs_signal[j]; }
        envelope[i] = sum / (end - start);
    }

    return envelope;
}

void spectrum_analyzer::design_envelope_filters() {
    // 设计包络分析用的带通滤波器
    // 这里使用简单的Butterworth滤波器设计
    // 实际中应该使用更专业的滤波器设计库

    double fs = config_.sampling_rate;
    double f_low = config_.envelope_freq_low;
    double f_high = config_.envelope_freq_high;

    // 归一化频率
    double nyquist = fs / 2.0;
    double w_low = f_low / nyquist;
    double w_high = f_high / nyquist;

    // 4阶Butterworth带通滤波器系数（简化）
    // 实际中应该使用滤波器设计工具生成
    envelope_bp_coeffs_a_ = { 1.0, -3.1806, 3.8612, -2.1122, 0.4383 };
    envelope_bp_coeffs_b_ = { 0.0029, 0.0, -0.0058, 0.0, 0.0029 };

    // 低通滤波器用于包络提取
    double f_cutoff = 1000.0; // 包络低通截止频率
    double w_cutoff = f_cutoff / nyquist;

    envelope_lp_coeffs_a_ = { 1.0, -2.3741, 1.9294, -0.5321 };
    envelope_lp_coeffs_b_ = { 0.0029, 0.0087, 0.0087, 0.0029 };
}

// ==================== 实时处理 ====================

void spectrum_analyzer::start_realtime(double update_rate_hz) {
    if (realtime_running_) { return; }

    realtime_running_ = true;
    realtime_thread_ = std::thread(&spectrum_analyzer::realtime_worker, this);
}

void spectrum_analyzer::stop_realtime() {
    if (!realtime_running_) { return; }

    realtime_running_ = false;
    realtime_cv_.notify_all();

    if (realtime_thread_.joinable()) { realtime_thread_.join(); }
}

void spectrum_analyzer::push_realtime_data(const std::vector<double>& data, uint64_t timestamp) {
    if (!realtime_running_) { return; }

    {
        std::lock_guard<std::mutex> lock(realtime_mutex_);
        realtime_queue_.push({ data, timestamp });
    }
    realtime_cv_.notify_one();
}

void spectrum_analyzer::realtime_worker() {
    while (realtime_running_) {
        std::unique_lock<std::mutex> lock(realtime_mutex_);

        if (realtime_queue_.empty()) {
            realtime_cv_.wait_for(lock, std::chrono::milliseconds(10));
            continue;
        }

        auto data = std::move(realtime_queue_.front());
        realtime_queue_.pop();
        lock.unlock();

        // 处理数据
        try {
            chart_spectrum_data spectrum = compute_fft(data.data, "realtime");

            if (realtime_callback_) { realtime_callback_(spectrum, data.timestamp); }
        }
        catch (const std::exception& e) {
            std::cerr << "Realtime spectrum processing error: " << e.what() << std::endl;
        }
    }
}

// ==================== 静态工具方法 ====================

std::vector<double> spectrum_analyzer::create_window(WindowType type, size_t size, double param) {
    std::vector<double> window(size, 1.0);

    switch (type) {
    case WindowType::RECTANGULAR:
        // 已经是1.0
        break;

    case WindowType::HANN:
        for (size_t n = 0; n < size; ++n) { window[n] = hanning_window(n, size); }
        break;

    case WindowType::HAMMING:
        for (size_t n = 0; n < size; ++n) { window[n] = hamming_window(n, size); }
        break;

    case WindowType::BLACKMAN:
        for (size_t n = 0; n < size; ++n) { window[n] = blackman_window(n, size); }
        break;

    case WindowType::BLACKMAN_HARRIS:
        for (size_t n = 0; n < size; ++n) { window[n] = blackman_harris_window(n, size); }
        break;

    case WindowType::KAISER:
        for (size_t n = 0; n < size; ++n) { window[n] = kaiser_window(n, size, param); }
        break;

    case WindowType::FLAT_TOP:
        // 实现平顶窗
        for (size_t n = 0; n < size; ++n) {
            double x = 2.0 * M_PI * n / (size - 1);
            window[n]
                = 1.0 - 1.93 * cos(x) + 1.29 * cos(2 * x) - 0.388 * cos(3 * x) + 0.032 * cos(4 * x);
        }
        break;

    case WindowType::NUTTALL:
        for (size_t n = 0; n < size; ++n) {
            double x = 2.0 * M_PI * n / (size - 1);
            window[n]
                = 0.355768 - 0.487396 * cos(x) + 0.144232 * cos(2 * x) - 0.012604 * cos(3 * x);
        }
        break;

    default:
        // 保持矩形窗
        break;
    }

    return window;
}

double spectrum_analyzer::calculate_window_correction(
    const std::vector<double>& window,
    double overlap_ratio
) {
    if (window.empty()) { return 1.0; }

    // 计算窗函数的能量
    double window_energy = 0.0;
    for (double w : window) { window_energy += w * w; }
    window_energy /= window.size();

    // 计算重叠修正
    double overlap_factor = 1.0 / (1.0 - overlap_ratio);

    return sqrt(window_energy * overlap_factor);
}

} // namespace ba7lya::dsp
