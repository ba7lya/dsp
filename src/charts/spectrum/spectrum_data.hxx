// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA







/// @brief 频谱数据容器
class chart_spectrum_data {
public:
    chart_spectrum_data() = default;
    
    /// @brief 构造函数
    chart_spectrum_data(const std::vector<std::complex<double>>& data,
                 double sampling_rate, 
                 uint32_t fft_size,
                 const std::string& label = "");
    
    // 基本信息
    const std::string& label() const { return label_; }
    double sampling_rate() const { return sampling_rate_; }
    uint32_t fft_size() const { return fft_size_; }
    size_t num_points() const { return data_.size(); }
    
    // 数据访问
    const std::vector<std::complex<double>>& complex_data() const { return data_; }
    std::vector<double> magnitude() const;
    std::vector<double> power() const;
    std::vector<double> db(double ref = 1.0) const;
    std::vector<double> phase() const;
    
    // 频率轴
    std::vector<double> frequency_axis() const;
    double frequency_at(size_t index) const;
    size_t index_at_frequency(double freq) const;
    
    // 统计特征
    double rms() const;
    double crest_factor() const;
    double kurtosis() const;
    double peak_value() const;
    size_t peak_index() const;
    double peak_frequency() const;
    double mean_frequency() const;
    double median_frequency() const;
    
    // 频带分析
    double band_energy(double f_low, double f_high) const;
    double band_rms(double f_low, double f_high) const;
    double band_peak(double f_low, double f_high) const;
    std::vector<double> band_peaks(double f_low, double f_high, 
                                  uint32_t num_peaks = 5) const;
    
    // 轴承诊断专用
    struct bearing_features {
        double overall_level = 0.0;
        double bpfo_level = 0.0;
        double bpfi_level = 0.0;
        double bsf_level = 0.0;
        double resonance_level = 0.0;
        double harmonicity = 0.0;      ///< 谐波度
        double sideband_index = 0.0;   ///< 边带指数
        std::vector<double> harmonic_ratios;
    };
    bearing_features extract_bearing_features(const bearing_freq_bands& bands) const;
    
    // 数据操作
    chart_spectrum_data apply_window(WindowType window, double param = 0.0) const;
    chart_spectrum_data filter(double f_low, double f_high, bool bandpass = true) const;
    chart_spectrum_data resample(double new_sampling_rate) const;
    chart_spectrum_data smooth(uint32_t window_size = 3) const;
    
    // 文件I/O
    bool save_to_csv(const std::string& filename, 
                    bool include_phase = false) const;
    bool save_to_mat(const std::string& filename) const;

private:
    std::vector<std::complex<double>> data_;
    double sampling_rate_ = 0.0;
    uint32_t fft_size_ = 0;
    std::string label_;

    // 缓存
    mutable std::vector<double> cached_freq_axis_;
    mutable bool freq_axis_cached_ = false;

    void ensure_freq_axis_cached() const;
};
