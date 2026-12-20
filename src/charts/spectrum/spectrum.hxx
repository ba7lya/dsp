// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file spectrum.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2024-09-22
/// @copyright Copyright (c) 2024
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief 重排选项
///
enum class spectrum_layout {
    STANDARD, ///< 标准格式 [0, fs/2, -fs/2, 0)
    SHIFTED   ///< 零频居中 [-fs/2, 0, fs/2)
};

///
/// @brief 频谱数据容器
///
class chart_spectrum_data {
public:
    /// @brief 获取指定频率范围的索引
    std::pair<size_t, size_t> get_freq_range(double f_low, double f_high) const;

    /// @brief 获取指定时间范围的索引
    std::pair<size_t, size_t> get_time_range(double t_start, double t_end) const;

    /// @brief 转换为幅度谱
    std::vector<std::vector<double>> to_magnitude() const;

    /// @brief 转换为分贝谱
    std::vector<std::vector<double>> to_db(double ref = 1.0) const;

    /// @brief 获取指定频带的包络
    std::vector<double> get_band_envelope(double f_low, double f_high, uint32_t channel = 0) const;

private:
    std::vector<std::vector<std::complex<double>>> data; ///< 频谱数据[帧][频点]
    std::vector<double> time_vector;                     ///< 时间轴（秒）
    std::vector<double> freq_vector;                     ///< 频率轴（Hz）
    uint32_t num_frames = 0;
    uint32_t num_bins = 0;
    uint32_t num_channels = 0;
    double sampling_rate = 0.0;
};

///
/// @brief 频谱图
///
class spectrum {
public:
    spectrum();
    ~spectrum();

private:
};

spectrum::spectrum() {}

spectrum::~spectrum() {}

} // namespace ba7lya::dsp
