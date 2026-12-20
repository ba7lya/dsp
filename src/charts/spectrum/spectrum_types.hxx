// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#pragma once

#include <complex>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace ba7lya::dsp {

/// @brief 频谱类型
enum class spectrum_type {
    LINEAR,        ///< 线性谱
    POWER,         ///< 功率谱
    POWER_DENSITY, ///< 功率谱密度
    LOG,           ///< 对数谱
    DB,            ///< 分贝谱
    PHASE,         ///< 相位谱
    COHERENCE,     ///< 相干谱
    TRANSFER,      ///< 传递函数
    CROSS,         ///< 互谱
    ENVELOPE,      ///< 包络谱（轴承诊断核心）
    CEPSTRUM,      ///< 倒谱
    ORDER          ///< 阶次谱
};

/// @brief 平均方法
enum class averaging_method {
    NONE,        ///< 无平均
    LINEAR,      ///< 线性平均
    EXPONENTIAL, ///< 指数平均
    PEAK_HOLD,   ///< 峰值保持
    RMS,         ///< RMS平均
    TIME_SYNC,   ///< 时间同步平均
    OVERLAP      ///< 重叠平均
};

///
/// @brief 轴承故障频带定义
///
class bearing_freq_bands {
public:
    /// @brief 验证频带有效性
    bool validate() const;

    /// @brief 获取所有频带
    std::vector<std::pair<std::string, std::pair<double, double>>> get_all_bands() const;

public:
    double bpfo_low = 0.0;       ///< BPFO频带低端
    double bpfo_high = 0.0;      ///< BPFO频带高端
    double bpfi_low = 0.0;       ///< BPFI频带低端
    double bpfi_high = 0.0;      ///< BPFI频带高端
    double bsf_low = 0.0;        ///< BSF频带低端
    double bsf_high = 0.0;       ///< BSF频带高端
    double resonance_low = 0.0;  ///< 共振频带低端
    double resonance_high = 0.0; ///< 共振频带高端
};

///
/// @brief 频谱配置
///
class spectrum_config {
public:
    /// @brief 验证配置
    bool validate() const;

    /// @brief 计算频率分辨率
    double frequency_resolution() const;

    /// @brief 计算有效分析带宽
    double effective_noise_bandwidth() const;

    /// @brief 计算等效噪声带宽
    double equivalent_noise_bandwidth() const;

    /// @brief 转换为字符串
    std::string to_string() const;

private:
    // 基本参数
    uint32_t fft_size = 4096;       ///< FFT长度
    double sampling_rate = 51200.0; ///< 采样率 (Hz)
    uint32_t num_averages = 1;      ///< 平均次数
    averaging_method averaging = averaging_method::NONE;
    double overlap_ratio = 0.5; ///< 重叠比例 (0-1)

    // 窗函数
    WindowType window_type = WindowType::HANN;
    double window_param = 0.0;         ///< 窗参数（如Kaiser beta）
    std::vector<double> custom_window; ///< 自定义窗

    // 处理选项
    bool remove_dc = true;           ///< 去除直流
    bool detrend = true;             ///< 去趋势
    bool compensate_window = true;   ///< 窗函数补偿
    bool normalize_energy = false;   ///< 能量归一化
    bool conjugate_symmetric = true; ///< 共轭对称输出

    // 轴承诊断专用
    bearing_freq_bands bearing_bands;      ///< 轴承故障频带
    bool enable_envelope = true;         ///< 启用包络分析
    double envelope_freq_low = 1000.0;   ///< 包络分析低通频率
    double envelope_freq_high = 20000.0; ///< 包络分析高通频率
    uint32_t envelope_fft_size = 1024;   ///< 包络谱FFT长度

    // 输出控制
    spectrum_type output_type = spectrum_type::POWER;
    bool return_one_sided = true; ///< 只返回单边谱
    bool return_nyquist = true;   ///< 包含奈奎斯特频率
    double db_reference = 1.0;    ///< 分贝参考值

    // 性能优化
    uint32_t num_threads = 0;  ///< 0=自动检测
    bool use_gpu = false;      ///< GPU加速
    bool cache_windows = true; ///< 缓存窗函数
};

/// @brief 频谱对比结果
struct spectrum_comparison {
public:
    /// @brief 判断是否通过阈值
    bool passed(double threshold) const;

    /// @brief 转换为字符串
    std::string to_string() const;

private:
    double correlation = 0.0;          ///< 相关系数
    double coherence = 0.0;            ///< 相干系数
    double mean_difference = 0.0;      ///< 平均差异
    double rms_difference = 0.0;       ///< RMS差异
    double peak_difference = 0.0;      ///< 峰值差异
    std::vector<double> diff_spectrum; ///< 差异谱
};

} // namespace ba7lya::dsp
