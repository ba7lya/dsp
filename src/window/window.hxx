// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file window.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-02-27
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <functional>
#include <map>
#include <memory>
#include <numbers>
#include <optional>
#include <string>
#include <vector>

#include "window.hxx"

namespace ba7lya::dsp {

template<typename T>
constexpr T pi = std::numbers::pi_v<T>;

///
/// @brief 窗函数类型
///
enum class window_type {
    BARTLETT,        // 巴特利特窗(三角窗)
    BLACKMAN,        // 布莱克曼窗
    BLACKMAN_HARRIS, // 布莱克曼-哈里斯窗
    FLATTOP,         // 平顶窗(幅值精度高)
    GAUSSIAN,        // 高斯窗
    HAMMING,         // 汉明窗
    HANNING,         // 汉宁窗
    KAISER,          // 凯泽窗(参数化)
    NUTTALL,         // 纳托尔窗
    RECTANGULAR,     // 矩形窗
    TUKEY,           // 图基窗
    CUSTOM           // 自定义窗
};

///
/// @brief 窗函数配置参数
/// @details 用于定义窗函数的形状、尺寸等可调参数
///
struct window_params {
    // 基本配置
    window_type type = window_type::HANNING; // 窗类型
    int size = 1024;                         // 窗长度（点数）
    bool symmetric = true;                   // true: 对称窗, false: 周期窗

    // 窗特定形状参数
    double alpha = 0.0; // 通用形状参数（部分窗类型使用）
    double beta = 0.0;  // 凯泽窗形状参数 β
    double sigma = 0.0; // 高斯窗标准差参数 σ
    double r = 0.0;     // 图基窗边缘长度比

    // 采样参数（用于某些分析）
    double sampling_rate = 0.0; // 采样率（Hz），可选
    int fft_size = 0;           // FFT点数，0表示等于窗长
};

///
/// @brief 指标
///
struct metric {
    float avg; // 平均值
    float max; // 最大值
    float min; // 最小值
    float rms; // 均方根值
};

///
/// @brief 窗函数性能指标
/// @details 计算得到的窗函数性能量化指标
///
struct window_metrics {
    // 增益与能量特性
    double coherent_gain = 1.0;   // 相干增益
    double processing_gain = 0.0; // 处理增益 (dB)

    // 等效噪声带宽
    double enbw = 1.0;        // 等效噪声带宽 (bins)
    double enbw_max;          // 最大ENBW
    double enbw_weight = 0.5; //

    double noise_gain = 0.0;      // 噪声增益
    double noise_bandwidth = 0.0; // 噪声带宽 (Hz)

    double mainlobe_width = 0.0;    // 主瓣3dB宽度 (bins)
    double mainlobe_width_hz = 0.0; // 主瓣3dB宽度 (Hz)

    // 旁瓣特性
    double sidelobe_atten = 0.0;      // 峰值旁瓣衰减 (dB)
    double sidelobe_atten_peak = 0.0; // 峰值旁瓣衰减 (dB)
    double sidelobe_atten_avg = 0.0;  // 平均旁瓣衰减 (dB)
    double sidelobe_atten_max = 0.0;  // 最大旁瓣衰减 (dB)
    double asymptotic_decay = 0.0;    // 渐进衰减率 (dB/octave)

    // 损耗特性
    double scallop_loss = 0.0;  // 扇形损失 (dB)
    double overlap_loss = 0.0;  // 重叠损失 (dB)
    double mismatch_loss = 0.0; // 失配损失 (dB)

    // 频率分辨率
    double bin_width = 0.0;            // 频率分辨率 (Hz/bin)
    double effective_resolution = 0.0; // 有效分辨率 (Hz)

    // 动态范围
    double dynamic_range = 0.0;   // 动态范围 (dB)
    double snr_improvement = 0.0; // SNR改善因子

    // 谱泄漏指标
    double leakage_factor = 0.0;         // 泄漏因子
    double spectral_concentration = 0.0; // 谱集中度
};

///
/// @brief 约束条件
///
struct criteria {
    std::optional<float> max = 1.0; // 最大允许值
    std::optional<float> min = 1.0; // 最小允许值
    std::optional<float> tgt = 1.5; // 目标值
    std::optional<float> wgt = 1.0; // 权重
    std::optional<float> tol = 0.2; // 容差
};

///
/// @brief 波瓣
///
struct lobe {};

///
/// @brief 主瓣
///
struct mainlobe : public lobe {};

///
/// @brief 旁瓣
///
struct sidelobe : public lobe {};

///
/// @brief 窗函数设计约束条件
///
struct window_criteria {
    criteria coherent_gain;    // 相干增益
    criteria enbw;             // 带宽
    criteria mainlobe_width;   // 主瓣宽度
    criteria sidelobe_atten;   // 旁瓣衰减
    criteria sidelobe_level;   // 旁瓣电平
    criteria asymptotic_decay; // 渐进衰减
    criteria scallop_loss;     // 扇形损失
    criteria overlap_loss;     // 重叠损失
    criteria dynamic_range;    // 动态范围
    criteria freq_res;         // 频率分辨率
    criteria bin_width;        // 频率分箱
};

///
/// @brief 窗函数接口
///
class window {
public:
    virtual ~window() = default;

    // 生成窗函数系数
    virtual std::vector<double> generate(int size, bool symmetric = true) const = 0;

    // 生成并应用窗函数
    virtual void apply(std::vector<double>& signal) const = 0;
    virtual void apply(std::vector<std::complex<double>>& signal) const = 0;

    // 计算窗函数性能指标
    virtual double calc_coherent_gain() const = 0;
    virtual double calculate_enbw() const = 0;
    virtual double calc_scallop_loss() const = 0;

    // 频谱特性
    virtual std::vector<double> get_freq_resp(int nfft = 4096) const = 0;
};

///
/// @brief 窗函数基类
///
class window_base : public window {
protected:
    // 计算对称/周期窗索引
    virtual double get_index(const int n, const int N, const bool symmetric) const {
        // 对称窗：n = 0..N-1, 中心在 (N-1)/2
        if (symmetric) { return static_cast<double>(n) - static_cast<double>(N - 1) / 2.0; }
        // 周期窗：n = 0..N-1, 中心在 N/2
        else { return static_cast<double>(n) - static_cast<double>(N) / 2.0; }
    }

    // 归一化索引到 [-0.5, 0.5]
    virtual double get_normalized_index(int n, int N, bool symmetric) const {
        if (symmetric) { return (static_cast<double>(n) / (N - 1)) - 0.5; }
        else { return (static_cast<double>(n) + 0.5) / N - 0.5; }
    }

public:
    virtual std::vector<double> generate(const int size, const bool symmetric = true)
        const override {
        std::vector<double> window(size);
        for (int n = 0; n < size; n++) { window[n] = calculate(n, size, symmetric); }
        return window;
    }

    virtual void apply(std::vector<double>& signal) const override {
        auto window = generate(static_cast<int>(signal.size()));
        for (size_t i = 0; i < signal.size(); i++) { signal[i] *= window[i]; }
    }

    virtual void apply(std::vector<std::complex<double>>& signal) const override {
        auto window = generate(static_cast<int>(signal.size()));
        for (size_t i = 0; i < signal.size(); i++) { signal[i] *= window[i]; }
    }

    virtual double calc_coherent_gain() const override {
        auto windows = generate(current_size, current_symmetric);
        double sum = 0.0;
        for (double window : windows) { sum += window; }
        return sum / windows.size();
    }

    virtual double calculate_enbw() const override {
        auto window = generate(current_size, current_symmetric);
        double sum1 = 0.0, sum2 = 0.0;
        for (double w : window) {
            sum1 += w;
            sum2 += w * w;
        }
        return (sum2 * window.size()) / (sum1 * sum1);
    }

    virtual double calc_scallop_loss() const override {
        // 计算扇形损失（最大插值误差）
        auto response = get_freq_resp();
        int center = static_cast<int>(response.size() / 2);
        double center_val = response[center];

        // 找到最近的零点
        int zero_bin = center + 1;
        while (zero_bin < response.size() && response[zero_bin] > response[zero_bin - 1]) {
            zero_bin++;
        }

        double bin_offset = 0.5; // 半bin偏移
        double loss
            = 20
            * std::log10(center_val / interpolate_frequency_response(response, center, bin_offset));
        return loss;
    }

    virtual std::vector<double> get_freq_resp(int nfft = 4096) const override {
        std::vector<double> window = generate(current_size, current_symmetric);
        std::vector<std::complex<double>> padded(window.size() + nfft, 0.0);

        // 零填充
        for (size_t i = 0; i < window.size(); i++) { padded[i] = window[i]; }

        // 计算FFT
        std::vector<std::complex<double>> spectrum = fft(padded);

        // 取幅度
        std::vector<double> magnitude(spectrum.size() / 2 + 1);
        for (size_t i = 0; i < magnitude.size(); i++) {
            magnitude[i] = 20 * std::log10(std::abs(spectrum[i]) + 1e-12);
        }

        return magnitude;
    }

protected:
    virtual double calculate(const int n, const int N, const bool symmetric) const = 0;

private:
    double interpolate_frequency_response(
        const std::vector<double>& response,
        int center,
        double offset
    ) const {
        // 线性插值
        int idx1 = center;
        int idx2 = center + 1;
        double alpha = offset;

        double val1 = response[idx1];
        double val2 = response[idx2];

        return val1 * (1 - alpha) + val2 * alpha;
    }

protected:
    int current_size = 0;
    bool current_symmetric = true;
    mutable std::vector<double> cached_window;
    mutable bool cache_valid = false;
};

///
/// @brief 矩形窗
///
class rectangular_window : public window {
public:
    double operator()(const int n, const int N, const bool symmetric) const {
        return 1.0; // 全为1
    }
};

///
/// @brief 三角窗
///
class bartlett_window : public window {
public:
    // 生成 Bartlett 窗
    static std::vector<double> generate(const size_t N, const bool symmetric = true) {
        std::vector<double> window(N);

        if (symmetric) { // 对称 Bartlett 窗
            for (size_t n = 0; n < N; ++n) {
                double m = static_cast<double>(n) - (N - 1) / 2.0;
                window[n] = 1.0 - 2.0 * std::abs(m) / (N - 1);
            }
        }
        else { // 周期性 Bartlett 窗
            for (size_t n = 0; n < N; ++n) {
                if (n <= (N - 1) / 2) { window[n] = 2.0 * n / (N - 1); }
                else { window[n] = 2.0 - 2.0 * n / (N - 1); }
            }
        }

        return window;
    }

    // 使用循环生成
    static std::vector<double> generate_circular(size_t N) {
        std::vector<double> window(N);
        size_t half = (N + 1) / 2;
        for (size_t n = 0; n < half; ++n) { window[n] = 2.0 * n / (N - 1); }
        for (size_t n = half; n < N; ++n) { window[n] = 2.0 - 2.0 * n / (N - 1); }
        return window;
    }

    // 快速生成（避免条件判断）
    static std::vector<double> generate_fast(size_t N) {
        std::vector<double> window(N);
        double scale = 2.0 / (N - 1);
        for (size_t n = 0; n < N; ++n) {
            double distance = std::abs(static_cast<double>(n) - (N - 1) / 2.0);
            window[n] = 1.0 - scale * distance;
        }
        return window;
    }

    // 应用 Bartlett 窗到信号
    template<typename T>
    static std::vector<T> apply(const std::vector<T>& signal) {
        size_t N = signal.size();
        auto window = generate(N);
        std::vector<T> result(N);
        for (size_t i = 0; i < N; ++i) { result[i] = signal[i] * static_cast<T>(window[i]); }
        return result;
    }
};

///
/// @brief 汉明窗
///
class hamming_window : public window {
public:
    /// @brief 构造函数
    /// @note 默认参数为标准系数
    hamming_window()
        : a0(0.54)
        , a1(0.46) {}

    /// @brief 构造函数
    /// @note 自定义系数
    hamming_window(double A0, double A1)
        : a0(A0)
        , a1(A1) {}

    double operator()(const int n, const int N, const bool symmetric) const {
        double a0 = 0.54;
        double a1 = 0.46;
        if (symmetric) { return a0 - a1 * std::cos(2.0 * pi<double> * n / (N - 1)); }
        else { return a0 - a1 * std::cos(2.0 * pi<double> * (n + 0.5) / N); }
    }

private:
    double a0, a1;
};

///
/// @brief 汉宁窗
///
class hanning_window : public window {
public:
    double operator()(const int n, const int N, const bool symmetric) const {
        if (symmetric) { return 0.5 * (1.0 - std::cos(2.0 * pi<double> * n / (N - 1))); }
        else { return 0.5 * (1.0 - std::cos(2.0 * pi<double> * (n + 0.5) / N)); }
    }
};

///
/// @brief 布莱克曼窗
///
class blackman_window : public window {
public:
    /// @brief 构造函数
    /// @note 默认参数为标准系数
    blackman_window()
        : a0(0.42)
        , a1(0.5)
        , a2(0.08) {}

    /// @brief 构造函数
    /// @note 自定义系数
    blackman_window(double A0, double A1, double A2)
        : a0(A0)
        , a1(A1)
        , a2(A2) {}

    double operator()(const size_t n, const size_t N, const bool symmetric) const {
        double theta = 0;
        if (symmetric) { theta = 2.0 * pi<double> * n / (N - 1); }
        else { theta = 2.0 * pi<double> * (n + 0.5) / N; }
        return a0 - a1 * std::cos(theta) + a2 * std::cos(2.0 * theta);
    }

private:
    double a0, a1, a2;
};

///
/// @brief 布莱克曼-哈里斯窗
///
class blackman_harris_window : public window {
public:
    /// @brief 构造函数
    /// @note 默认参数为标准系数
    blackman_harris_window()
        : a0(0.35875)
        , a1(0.48829)
        , a2(0.14128)
        , a3(0.01168) {}

    /// @brief 构造函数
    /// @note 自定义系数
    blackman_harris_window(double A0, double A1, double A2, double A3)
        : a0(A0)
        , a1(A1)
        , a2(A2)
        , a3(A3) {}

    double operator()(const int n, const int N, const bool symmetric) const {
        double theta = 0;
        if (symmetric) { theta = 2.0 * pi<double> * n / (N - 1); }
        else { theta = 2.0 * pi<double> * (n + 0.5) / N; }
        return a0 - a1 * std::cos(theta) + a2 * std::cos(2.0 * theta) - a3 * std::cos(3.0 * theta);
    }

private:
    double a0, a1, a2, a3;
};

///
/// @brief 平顶窗
///
class flattop_window : public window {
public:
    /// @brief 构造函数
    /// @note 默认参数为标准系数
    flattop_window()
        : a0(1.0)
        , a1(1.93)
        , a2(1.29)
        , a3(0.388)
        , a4(0.032) {}

    /// @brief 构造函数
    /// @note 自定义系数
    flattop_window(double A0, double A1, double A2, double A3, double A4)
        : a0(A0)
        , a1(A1)
        , a2(A2)
        , a3(A3)
        , a4(A4) {}

    double operator()(const int n, const int N, const bool symmetric) const {
        double theta = 0;
        if (symmetric) { theta = 2.0 * pi<double> * n / (N - 1); }
        else { theta = 2.0 * pi<double> * (n + 0.5) / N; }
        return a0                                                      //
             - a1 * std::cos(1.0 * theta) + a2 * std::cos(2.0 * theta) //
             - a3 * std::cos(3.0 * theta) + a4 * std::cos(4.0 * theta);
    }

private:
    double a0, a1, a2, a3, a4; // 系数
};

///
/// @brief 凯泽窗
///
class kaiser_window : public window {
public:
    explicit kaiser_window(const double beta = 8.0)
        : beta_(beta) {}

    void set_beta(const double beta) { beta_ = beta; }

    const double beta() const { return beta_; }

    double operator()(const int n, const int N, const bool symmetric) const {
        double x = get_normalized_index(n, N, symmetric) * 2.0; // [-1, 1]
        if (beta_ == 0.0) { return 1.0; }                       // 矩形窗
        double arg = beta_ * std::sqrt(1.0 - x * x);
        return std::cyl_bessel_i(0, arg) / std::cyl_bessel_i(0, beta_);
    }

private:
    double beta_; // 默认形状参数
};

///
/// @brief 高斯窗
///
class gaussian_window : public window {
public:
    explicit gaussian_window(double sigma = 0.4)
        : sigma_(sigma) {
        sigma_ = std::max(0.1, std::min(sigma_, 0.5)); // 限制范围
    }

    void set_sigma(const double s) { sigma_ = std::max(0.1, std::min(s, 0.5)); }

    const double sigma() const { return sigma_; }

    double operator()(const int n, const int N, const bool symmetric) const {
        double x = get_normalized_index(n, N, symmetric);
        return exp(-0.5 * pow(x / sigma_, 2));
    }

private:
    double sigma_ = 0.4; // 标准差参数
};

///
/// @brief 图基窗
///
class tukey_window : public window {
public:
    explicit tukey_window(double ratio = 0.5)
        : ratio_(std::max(0.0, std::min(ratio, 1.0))) {}

    void set_ratio(const double ratio) { ratio_ = std::max(0.0, std::min(ratio, 1.0)); }

    const double ratio() const { return ratio_; }

    double operator()(const int n, const int N, const bool symmetric) const {
        constexpr double pi = std::numbers::pi_v<double>;

        // 矩形窗
        if (ratio_ <= 0.0) { return 1.0; }

        // 汉宁窗
        if (ratio_ >= 1.0) {
            if (symmetric) { return 0.5 * (1.0 - std::cos(2.0 * pi * n / (N - 1))); }
            else { return 0.5 * (1.0 - std::cos(2.0 * pi * (n + 0.5) / N)); }
        }

        double pos;
        if (symmetric) { pos = static_cast<double>(n) / (N - 1); }
        else { pos = (static_cast<double>(n) + 0.5) / N; }

        if (pos < ratio_ / 2.0) { return 0.5 * (1.0 + std::cos(pi * (2.0 * pos / ratio_ - 1.0))); }
        else if (pos > 1.0 - ratio_ / 2.0) {
            return 0.5 * (1.0 + std::cos(pi * (2.0 * (1.0 - pos) / ratio_ - 1.0)));
        }
        else { return 1.0; }
    }

private:
    double ratio_ = 0.5; // 锥度比例 [0,1]
};

///
/// @brief 自适应窗函数
/// @note 根据信号特性调整窗参数
///
class adaptive_window : public window {
public:
    adaptive_window(window_type type = window_type::KAISER)
        : base_type(type) {
        // 默认调整器：基于信号动态范围
        parameter_adjuster = [](const std::vector<double>& signal) -> double
        {
            double rms = 0.0;
            double peak = 0.0;
            for (double val : signal) {
                rms += val * val;
                peak = std::max(peak, std::abs(val));
            }
            rms = std::sqrt(rms / signal.size());

            double crest_factor = peak / (rms + 1e-12);

            // 动态范围大 → 需要更好的旁瓣抑制
            if (crest_factor > 10.0) { return 12.0; }    // 高旁瓣抑制
            else if (crest_factor > 5.0) { return 8.0; } // 中等
            else { return 4.0; }                         // 低旁瓣抑制
        };
    }

    void set_param_adjuster(std::function<double(const std::vector<double>&)> adjuster) {
        parameter_adjuster = adjuster;
    }

    std::vector<double> generate(int size, bool symmetric = true) const override {
        auto window = window_factory::create(base_type);

        if (base_type == window_type::KAISER) {
            if (auto kaiser = dynamic_cast<kaiser_window*>(window.get())) {
                kaiser->set_beta(current_beta);
            }
        }

        return window->generate(size, symmetric);
    }

    void apply(std::vector<double>& signal) const override {
        // 基于信号调整参数
        current_beta = parameter_adjuster(signal);

        auto window = generate(static_cast<int>(signal.size()));
        for (size_t i = 0; i < signal.size(); i++) { signal[i] *= window[i]; }
    }

    // ... 其他接口实现

private:
    window_type base_type = window_type::KAISER;
    std::function<double(const std::vector<double>&)> parameter_adjuster;
    mutable double current_beta = 8.0;
};

} // namespace ba7lya::dsp
