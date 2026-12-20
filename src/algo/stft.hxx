// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file stft.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-02-25
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 短时傅里叶变换
///
class stft {
public:
    stft();
    ~stft();

private:
};

stft::stft() {}

stft::~stft() {}

///
/// @brief STFT输出格式
///
enum class output_format {
    complex,   ///< 复数输出
    MAGNITUDE, ///< 幅度谱
    POWER,     ///< 功率谱
    DB,        ///< 分贝谱
    PHASE,     ///< 相位谱
    REAL,      ///< 实部
    IMAGINARY  ///< 虚部
};

///
/// @brief 处理模式
///
enum class process_mode {
    STREAMING, ///< 流式处理（实时）
    BATCH,     ///< 批处理
    REAL_TIME  ///< 硬实时（固定延迟）
};

// 轴承诊断专用
struct bearing_analysis {
    bool enabled = false;
    double min_rpm = 0.0;                 ///< 最小转速
    double max_rpm = 6000.0;              ///< 最大转速
    double resonance_band_low = 5000.0;   ///< 共振带低端
    double resonance_band_high = 12000.0; ///< 共振带高端
};

/// @brief 实时STFT帧回调
using stft_cbk = std::function<
    void(const chart_spectrum_data& frame_data, uint64_t frame_index, uint64_t timestamp_ns)>;

///
/// @brief STFT配置参数
///
struct stft_cfg {
    // 基本参数
    uint32_t window_size = 1024; ///< 窗长度
    uint32_t hop_size = 256;     ///< 帧移
    uint32_t fft_size = 1024;    ///< FFT长度（>=window_size）
    uint32_t num_channels = 1;   ///< 通道数

    // 窗函数
    WindowType window_type = WindowType::HANN;
    double window_param = 0.0;         ///< 窗参数（如Kaiser的beta）
    std::vector<double> custom_window; ///< 自定义窗

    // 处理选项
    bool zero_padding = true;       ///< 是否补零
    bool remove_dc = true;          ///< 去除直流
    bool normalize_energy = false;  ///< 能量归一化
    double sampling_rate = 51200.0; ///< 采样率（Hz）

    // 输出控制
    output_format output_format = output_format::MAGNITUDE;
    spectrum_layout spectrum_layout = spectrum_layout::STANDARD;
    bool return_nyquist_only = true; ///< 只返回0~fs/2
    bool conjugate_symmetric = true; ///< 共轭对称（实输入）

    // 性能优化
    ProcessingMode processing_mode = ProcessingMode::STREAMING;
    uint32_t num_threads = 0;     ///< 0=自动
    bool use_gpu = false;         ///< GPU加速
    uint32_t batch_size = 1;      ///< 批处理大小
    double max_latency_ms = 10.0; ///< 最大延迟（实时模式）

    // 轴承诊断专用
    bearing_analysis bearing_analysis;

    /// @brief 验证参数
    bool validate() const;

    /// @brief 计算频率分辨率
    double frequency_resolution() const;

    /// @brief 计算时间分辨率
    double time_resolution() const;

    /// @brief 转换为字符串
    std::string to_string() const;
};

} // namespace ba7lya::dsp
