///
/// @file filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-02-05
/// @copyright Copyright (c) 2026
///

#pragma once

#include <atomic>
#include <complex>
#include <cstdint>
#include <functional>
#include <mutex>

#include "vector.hxx"

namespace ba7lya::dsp {

///
/// @brief 滤波器类型
///
enum class filter_type : uint8_t {
    LPF,  // 低通(抗混叠、阶次分析)
    HPF,  // 高通(去除直流漂移)
    BPF,  // 带通(聚焦特定频带，如轴承共振带)
    BSF,  // 带阻(去除工频干扰)
    NOTCH // 陷波(去除特定频率，如转速谐波)
};

///
/// @brief 滤波器设计方法
///
enum class filter_design {
    BUTTERWORTH,  ///< 巴特沃斯：最大平坦幅度响应
    CHEBYSHEV_I,  ///< 切比雪夫I型：通带等波纹，阻带单调
    CHEBYSHEV_II, ///< 切比雪夫II型：通带单调，阻带等波纹
    ELLIPTIC,     ///< 椭圆：最陡峭的过渡带
    BESSEL        ///< 贝塞尔：最大平坦群延迟(线性相位)
};

///
/// @brief 滤波器实现结构
///
enum class filter_form {
    DIRECT_FORM_I,
    DIRECT_FORM_II,
    TRANSPOSED_DIRECT_FORM_II, ///< 最常用，数值稳定
    SOS_CAscade                ///< 二阶节级联，高精度
};

///
/// @brief 滤波器状态
///
enum class filter_state {
    IDLE,        ///< 空闲
    INITIALIZED, ///< 已初始化
    ACTIVE,      ///< 运行中
    ERROR        ///< 错误状态
};

///
/// @brief PHM滤波器回调函数类型
///
using filter_callback
    = std::function<void(const filter_stats& stats, const std::vector<double>& filtered_data)>;

///
/// @brief 滤波器异常类
///
class filter_exception : public std::runtime_error {
public:
    explicit filter_exception(
        const std::string& msg,
        filter_state error_state = filter_state::ERROR
    )
        : std::runtime_error(msg)
        , state_(error_state) {}

    filter_state get_error_state() const { return state_; }

private:
    filter_state state_;
};

///
/// @brief 滤波器参数
///
struct filter_params {
    filter_type type = filter_type::LPF;
    filter_design design = filter_design::BUTTERWORTH;
    filter_form structure = filter_form::TRANSPOSED_DIRECT_FORM_II;

    // 关键频率参数(单位：Hz)
    double cutoff_frequency = 1000.0; ///< 截止频率(低通/高通)
    double center_frequency = 0.0;    ///< 中心频率(带通/带阻)
    double bandwidth = 0.0;           ///< 带宽(带通/带阻)
    double notch_frequency = 0.0;     ///< 陷波频率

    // 滤波器阶数与特性
    uint8_t order = 4;                  ///< 滤波器阶数
    double passband_ripple = 0.5;       ///< 通带纹波(dB)- 切比雪夫/椭圆
    double stopband_attenuation = 40.0; ///< 阻带衰减(dB)- 切比雪夫/椭圆

    // 采样参数
    double sampling_rate = 51200.0; ///< 采样率(Hz)

    // 动态更新参数
    bool dynamic_cutoff = false;       ///< 是否动态截止频率
    double cutoff_update_rate = 100.0; ///< 截止频率更新率(Hz)

    // 诊断参数
    bool enable_monitoring = true;      ///< 启用状态监控
    double max_allowed_latency = 0.001; ///< 最大允许延迟(秒)

    /// @brief 验证参数合理性
    bool validate() const;

    /// @brief 转换为字符串
    std::string to_string() const;
};

///
/// @brief 滤波器统计信息
///
struct filter_stats {
    uint64_t samples_processed = 0;          ///< 已处理样本数
    uint64_t filter_updates = 0;             ///< 滤波器更新次数
    double current_cutoff = 0.0;             ///< 当前截止频率
    double processing_latency_us = 0.0;      ///< 处理延迟(微秒)
    double max_amplitude_error = 0.0;        ///< 最大幅度误差
    filter_state state = filter_state::IDLE; ///< 当前状态

    // 频率响应监控(最近一次更新)
    std::vector<double> frequency_response; ///< 频率响应(dB)
    std::vector<double> phase_response;     ///< 相位响应(度)

    /// @brief 重置统计
    void reset();

    /// @brief 获取状态字符串
    std::string status_string() const;
};

///
/// @brief 阶次分析参数
///
struct OrderAnalysisParams {
    int samples_per_revolution = 1024; ///< 每转采样点数
    int max_analysis_order = 100;      ///< 最大分析阶次
    double safety_margin = 0.8;        ///< 安全系数
};

///
/// @brief 滤波器接口
/// @tparam T1 the type of the input samples
/// @tparam T2 the type of the filter coefficients
/// @tparam T3 the type of the output samples
///
template<class T1, class T2, class T3>
class filter {
public:
    filter() {}

    //! Filter a single sample.
    virtual T3 operator()(const T1 sample) { return filter(sample); }

    //! Filter a vector.
    virtual Vec<T3> operator()(const Vec<T1>& v);

    virtual ~filter() {}

protected:
    ///
    /// @brief Pure virtual filter function.
    /// @details This is where the real filtering is done. Implement this function to create a new
    /// filter.
    ///
    virtual T3 filter(const T1 sample) = 0;
};

template<class T1, class T2, class T3>
Vec<T3> filter<T1, T2, T3>::operator()(const Vec<T1>& x) {
    Vec<T3> y(x.length());
    for (int i = 0; i < x.length(); i++) { y[i] = filter(x[i]); }
    return y;
}

///
/// @brief 滤波器接口
///
class filter {
public:
    virtual ~filter() = default;

    // ==================== 生命周期管理 ====================

    /// @brief 初始化滤波器
    /// @param params 滤波器参数
    /// @throw filter_exception 参数无效时抛出
    virtual void initialize(const filter_params& params) = 0;

    /// @brief 重置滤波器状态(清零延迟线)
    virtual void reset() = 0;

    /// @brief 检查滤波器是否已初始化
    virtual bool is_initialized() const = 0;

    // ==================== 核心处理接口 ====================

    /// @brief 处理单一样本
    /// @param input 输入样本
    /// @return 滤波后输出
    virtual double process_sample(double input) = 0;

    /// @brief 批量处理数据(高效版本)
    /// @param input 输入数据向量
    /// @param output 输出数据向量(可原地处理)
    virtual void process_block(const std::vector<double>& input, std::vector<double>& output) = 0;

    /// @brief 实时处理(带回调)
    /// @param input 输入数据
    /// @param callback 处理完成回调
    virtual void process_async(const std::vector<double>& input, filter_callback callback) = 0;

    // ==================== 动态参数更新 ====================

    /// @brief 更新截止频率(用于阶次分析)
    /// @param new_cutoff 新的截止频率(Hz)
    /// @param smooth_transition 是否平滑过渡(防止瞬变)
    virtual void update_cutoff_frequency(double new_cutoff, bool smooth_transition = true) = 0;

    /// @brief 获取当前截止频率
    virtual double get_current_cutoff() const = 0;

    /// @brief 获取频率响应
    /// @param frequencies 频率点数组(Hz)
    /// @return 对应频率点的幅度响应(dB)
    virtual std::vector<double> get_frequency_response(const std::vector<double>& frequencies) = 0;

    /// @brief 获取群延迟
    /// @param frequencies 频率点数组
    /// @return 群延迟(样本数)
    virtual std::vector<double> get_group_delay(const std::vector<double>& frequencies) = 0;

    // ==================== 状态监控 ====================

    /// @brief 获取滤波器统计信息
    virtual filter_stats get_statistics() const = 0;

    /// @brief 获取当前状态
    virtual filter_state get_state() const = 0;

    /// @brief 添加状态监听器
    /// @param listener 状态变化回调
    virtual void add_state_listener(std::function<void(filter_state, filter_state)> listener) = 0;

    // ==================== 诊断功能 ====================

    /// @brief 自检：验证滤波器功能
    /// @return 错误信息，空字符串表示正常
    virtual std::string self_test() = 0;

    /// @brief 计算阶跃响应
    /// @param length 响应长度
    /// @return 阶跃响应
    virtual std::vector<double> get_step_response(size_t length) = 0;

    /// @brief 计算脉冲响应
    /// @param length 响应长度
    /// @return 脉冲响应
    virtual std::vector<double> get_impulse_response(size_t length) = 0;

protected:
    // 保护构造函数，确保只能通过工厂创建
    filter() = default;

private:
    // 禁止拷贝
    filter(const filter&) = delete;
    filter& operator=(const filter&) = delete;
};

///
/// @brief 滤波器实现基类
///
class filter_base : public filter {
public:
    filter_base();
    virtual ~filter_base() = default;

    // filter接口实现
    void initialize(const filter_params& params) override;
    void reset() override;
    bool is_initialized() const override;

    double process_sample(double input) override;
    void process_block(const std::vector<double>& input, std::vector<double>& output) override;
    void process_async(const std::vector<double>& input, filter_callback callback) override;

    void update_cutoff_frequency(double new_cutoff, bool smooth_transition) override;
    double get_current_cutoff() const override;

    filter_stats get_statistics() const override;
    filter_state get_state() const override;

    void add_state_listener(std::function<void(filter_state, filter_state)> listener) override;

    std::string self_test() override;

protected:
    // 子类需要实现的接口
    virtual void design_filter() = 0;
    virtual void update_coefficients() = 0;
    virtual double process_sample_impl(double input) = 0;
    virtual void reset_state_impl() = 0;

    // 工具方法
    virtual std::vector<double> compute_frequency_response_impl(
        const std::vector<double>& frequencies
    );
    virtual std::vector<double> compute_group_delay_impl(const std::vector<double>& frequencies);

    // 成员变量
    filter_params params_;
    filter_stats stats_;
    filter_state state_ = filter_state::IDLE;

    // 线程安全
    mutable std::mutex coeff_mutex_;
    mutable std::mutex state_mutex_;

private:
    // 内部方法
    void set_state(filter_state new_state);
    void update_stats(size_t samples_processed, double latency_us);

    std::vector<std::function<void(filter_state, filter_state)>> state_listeners_;
    std::atomic<uint64_t> async_counter_ { 0 };

    // 平滑过渡
    struct SmoothTransition {
        double target_cutoff = 0.0;
        double current_cutoff = 0.0;
        double step_size = 0.0;
        bool active = false;
    } smooth_transition_;

    void update_smooth_transition();
};

///
/// @brief 滤波器性能评估
///
class FilterPerformanceEvaluator {
public:
    struct FilterMetrics {
        double attenuation_at_stopband; // 阻带衰减
        double ripple_in_passband;      // 通带纹波
        double group_delay_variation;   // 群延迟变化
        double transition_width;        // 过渡带宽度
    };

    FilterMetrics evaluateAntiAliasFilter(
        const std::vector<double>& coeffs,
        double fs,
        double f_cutoff
    ) {
        FilterMetrics metrics;

        // 计算频率响应
        int nfft = 4096;
        std::vector<std::complex<double>> freq_response = computeFrequencyResponse(coeffs, nfft);

        // 计算阻带衰减(在f_cutoff*1.2处)
        int stopband_bin = static_cast<int>(f_cutoff * 1.2 * nfft / fs);
        metrics.attenuation_at_stopband = -20 * log10(abs(freq_response[stopband_bin]));

        // 计算通带纹波
        int passband_end = static_cast<int>(f_cutoff * 0.8 * nfft / fs);
        double max_val = 0, min_val = INFINITY;
        for (int i = 0; i <= passband_end; i++) {
            double mag = std::abs(freq_response[i]);
            max_val = std::max(max_val, mag);
            min_val = std::min(min_val, mag);
        }
        metrics.ripple_in_passband = 20 * std::log10(max_val / min_val);

        return metrics;
    }

    bool isAntiAliasFilterAdequate(const FilterMetrics& metrics, double target_attenuation = 60.0) {
        return metrics.attenuation_at_stopband >= target_attenuation
            && metrics.ripple_in_passband <= 0.1; // 0.1dB纹波
    }
};

} // namespace ba7lya::dsp
