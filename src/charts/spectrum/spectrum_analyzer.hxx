// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
///
///

#pragma once
#include <atomic>
#include <condition_variable>
#include <fftw3.h>
#include <future>
#include <memory>
#include <mutex>
#include <queue>

#include "bearing.hxx"
#include "spectrum_types.hxx"

namespace ba7lya::dsp {

// ==================== FFTW智能指针包装 ====================

struct fftw_plan_deleter {
    void operator()(fftw_plan plan) const {
        if (plan) { fftw_destroy_plan(plan); }
    }
};

using FFTWPlanPtr = std::unique_ptr<fftw_plan_s, fftw_plan_deleter>;

struct fftw_complex_deleter {
    void operator()(void* ptr) const {
        if (ptr) { fftw_free(ptr); }
    }
};

using FFTWComplexPtr = std::unique_ptr<fftw_complex, fftw_complex_deleter>;

///
/// @brief 频谱分析器接口
///
class spectrum_analyzer {
public:
    explicit spectrum_analyzer(const spectrum_config& config);
    virtual ~spectrum_analyzer();

    // 禁止拷贝
    spectrum_analyzer(const spectrum_analyzer&) = delete;
    spectrum_analyzer& operator=(const spectrum_analyzer&) = delete;

    // ==================== 配置管理 ====================

    /// @brief 重新配置分析器
    void reconfigure(const spectrum_config& new_config);

    /// @brief 获取当前配置
    const spectrum_config& get_config() const { return config_; }

    /// @brief 预热FFTW
    void warmup(size_t num_iterations = 10);

    // ==================== 核心频谱计算 ====================

    /// @brief 计算FFT
    chart_spectrum_data compute_fft(const std::vector<double>& time_data, const std::string& label = "");

    /// @brief 计算功率谱
    chart_spectrum_data compute_power_spectrum(const std::vector<double>& time_data);

    /// @brief 计算功率谱密度
    chart_spectrum_data compute_psd(const std::vector<double>& time_data);

    /// @brief 计算自相关函数
    std::vector<double> compute_autocorrelation(const std::vector<double>& time_data);

    /// @brief 计算互相关
    std::vector<double> compute_cross_correlation(
        const std::vector<double>& data1,
        const std::vector<double>& data2
    );

    /// @brief 计算传递函数
    chart_spectrum_data compute_transfer_function(
        const std::vector<double>& input,
        const std::vector<double>& output
    );

    /// @brief 计算相干函数
    chart_spectrum_data compute_coherence(
        const std::vector<double>& input,
        const std::vector<double>& output
    );

    // ==================== 轴承诊断专用 ====================

    /// @brief 计算包络谱（轴承故障诊断核心）
    chart_spectrum_data compute_envelope_spectrum(
        const std::vector<double>& vibration,
        const Bearing& bearing,
        double rpm
    );

    /// @brief 计算共振解调谱
    chart_spectrum_data compute_resonance_demodulation(
        const std::vector<double>& vibration,
        double center_freq,
        double bandwidth
    );

    /// @brief 计算阶次谱
    chart_spectrum_data compute_order_spectrum(
        const std::vector<double>& vibration,
        const std::vector<double>& tacho_signal,
        uint32_t samples_per_rev = 1024
    );

    /// @brief 计算倒谱
    chart_spectrum_data compute_cepstrum(const std::vector<double>& time_data);

    BearingDiagnosis diagnose_bearing(
        const std::vector<double>& vibration,
        const Bearing& bearing,
        double rpm
    );

    // ==================== 平均与统计 ====================

    /// @brief 开始平均
    void start_averaging();

    /// @brief 添加数据到平均
    void add_to_average(const std::vector<double>& time_data);

    /// @brief 获取平均结果
    chart_spectrum_data get_average_result();

    /// @brief 重置平均
    void reset_averaging();

    // ==================== 实时处理 ====================

    /// @brief 设置实时处理回调
    using RealtimeCallback = std::function<void(const chart_spectrum_data&, uint64_t)>;
    void set_realtime_callback(RealtimeCallback callback);

    /// @brief 启动实时处理
    void start_realtime(double update_rate_hz = 10.0);

    /// @brief 停止实时处理
    void stop_realtime();

    /// @brief 推送实时数据
    void push_realtime_data(const std::vector<double>& data, uint64_t timestamp = 0);

    // ==================== 工具方法 ====================

    /// @brief 创建窗函数
    static std::vector<double> create_window(WindowType type, size_t size, double param = 0.0);

    /// @brief 计算窗函数修正因子
    static double calculate_window_correction(
        const std::vector<double>& window,
        double overlap_ratio = 0.5
    );

    /// @brief 频率到索引转换
    size_t frequency_to_index(double freq) const;

    /// @brief 索引到频率转换
    double index_to_frequency(size_t index) const;

    /// @brief 获取频率轴
    std::vector<double> get_frequency_axis() const;

    // ==================== 性能与状态 ====================

    struct performance_stats {
        uint64_t ffts_computed = 0;
        double avg_fft_time_us = 0.0;
        double max_fft_time_us = 0.0;
        double memory_usage_mb = 0.0;
        uint32_t average_count = 0;
    };

    performance_stats get_performance_stats() const;

    /// @brief 性能测试
    double benchmark(size_t data_size, uint32_t iterations = 1000);

private:
    // 初始化
    void initialize();
    void initialize_fftw();
    void initialize_windows();
    void cleanup();

    // 核心处理函数
    void process_fft(const double* input, std::complex<double>* output);
    void apply_window(double* data, size_t size);
    void remove_dc_and_trend(double* data, size_t size);

    // 轴承专用处理
    std::vector<double> extract_envelope(
        const std::vector<double>& signal,
        double f_low,
        double f_high
    );
    std::vector<double> bandpass_filter(
        const std::vector<double>& signal,
        double f_low,
        double f_high
    );

    // 实时处理线程
    void realtime_worker();

    // 平均处理
    struct average_buffer {
        std::vector<std::complex<double>> sum;
        std::vector<std::complex<double>> sum_squares;
        uint32_t count = 0;
    };

    // 成员变量
    spectrum_config config_;

    // FFTW相关
    FFTWPlanPtr fft_plan_;
    FFTWPlanPtr ifft_plan_;
    double* fftw_input_ = nullptr;
    fftw_complex* fftw_output_ = nullptr;

    // 窗函数
    std::vector<double> analysis_window_;
    std::vector<double> synthesis_window_;
    double window_correction_factor_ = 1.0;
    double overlap_correction_factor_ = 1.0;

    // 平均处理
    average_buffer average_buffer_;
    std::mutex average_mutex_;

    // 实时处理
    std::atomic<bool> realtime_running_ { false };
    std::thread realtime_thread_;
    std::mutex realtime_mutex_;
    std::condition_variable realtime_cv_;

    struct realtime_data {
        std::vector<double> data;
        uint64_t timestamp;
    };

    std::queue<realtime_data> realtime_queue_;
    RealtimeCallback realtime_callback_;

    // 性能统计
    mutable std::mutex stats_mutex_;
    performance_stats stats_;
    std::chrono::high_resolution_clock::time_point last_stats_update_;

    // 滤波器系数（用于包络分析）
    std::vector<double> envelope_bp_coeffs_a_;
    std::vector<double> envelope_bp_coeffs_b_;
    std::vector<double> envelope_lp_coeffs_a_;
    std::vector<double> envelope_lp_coeffs_b_;

    void design_envelope_filters();
};

} // namespace ba7lya::dsp
