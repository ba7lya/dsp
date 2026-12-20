// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA







// ==================== SpectrumData 实现 ====================

chart_spectrum_data::chart_spectrum_data(const std::vector<std::complex<double>>& data,
                           double sampling_rate,
                           uint32_t fft_size,
                           const std::string& label)
    : data_(data)
    , sampling_rate_(sampling_rate)
    , fft_size_(fft_size)
    , label_(label) {}

std::vector<double> chart_spectrum_data::magnitude() const {
    std::vector<double> mag(data_.size());
    for (size_t i = 0; i < data_.size(); ++i) {
        mag[i] = std::abs(data_[i]);
    }
    return mag;
}

std::vector<double> chart_spectrum_data::power() const {
    std::vector<double> pwr(data_.size());
    for (size_t i = 0; i < data_.size(); ++i) {
        double mag = std::abs(data_[i]);
        pwr[i] = mag * mag;
    }
    return pwr;
}

std::vector<double> chart_spectrum_data::db(double ref) const {
    auto mag = magnitude();
    for (auto& val : mag) {
        val = 20.0 * log10(std::max(val, 1e-12) / ref);
    }
    return mag;
}

std::vector<double> chart_spectrum_data::phase() const {
    std::vector<double> ph(data_.size());
    for (size_t i = 0; i < data_.size(); ++i) {
        ph[i] = std::arg(data_[i]);
    }
    return ph;
}

void chart_spectrum_data::ensure_freq_axis_cached() const {
    if (!freq_axis_cached_) {
        cached_freq_axis_.resize(data_.size());
        double df = sampling_rate_ / fft_size_;
        for (size_t i = 0; i < data_.size(); ++i) {
            cached_freq_axis_[i] = i * df;
        }
        freq_axis_cached_ = true;
    }
}

std::vector<double> chart_spectrum_data::frequency_axis() const {
    ensure_freq_axis_cached();
    return cached_freq_axis_;
}

double chart_spectrum_data::frequency_at(size_t index) const {
    ensure_freq_axis_cached();
    if (index < cached_freq_axis_.size()) {
        return cached_freq_axis_[index];
    }
    return 0.0;
}

size_t chart_spectrum_data::index_at_frequency(double freq) const {
    ensure_freq_axis_cached();
    if (cached_freq_axis_.empty()) return 0;
    
    auto it = std::lower_bound(cached_freq_axis_.begin(), 
                              cached_freq_axis_.end(), freq);
    if (it == cached_freq_axis_.end()) {
        return cached_freq_axis_.size() - 1;
    }
    return std::distance(cached_freq_axis_.begin(), it);
}

double chart_spectrum_data::rms() const {
    auto pwr = power();
    double sum = std::accumulate(pwr.begin(), pwr.end(), 0.0);
    return std::sqrt(sum / pwr.size());
}

double chart_spectrum_data::crest_factor() const {
    auto mag = magnitude();
    double peak = *std::max_element(mag.begin(), mag.end());
    double rms_val = rms();
    return (rms_val > 0) ? peak / rms_val : 0.0;
}

double chart_spectrum_data::kurtosis() const {
    auto mag = magnitude();
    double mean = std::accumulate(mag.begin(), mag.end(), 0.0) / mag.size();
    
    double sum2 = 0.0, sum4 = 0.0;
    for (double val : mag) {
        double diff = val - mean;
        double diff2 = diff * diff;
        sum2 += diff2;
        sum4 += diff2 * diff2;
    }
    
    double variance = sum2 / mag.size();
    return (variance > 0) ? (sum4 / mag.size()) / (variance * variance) : 0.0;
}

double chart_spectrum_data::peak_value() const {
    auto mag = magnitude();
    return *std::max_element(mag.begin(), mag.end());
}

size_t chart_spectrum_data::peak_index() const {
    auto mag = magnitude();
    return std::distance(mag.begin(), 
                        std::max_element(mag.begin(), mag.end()));
}

double chart_spectrum_data::peak_frequency() const {
    return frequency_at(peak_index());
}

double chart_spectrum_data::band_energy(double f_low, double f_high) const {
    size_t idx_low = index_at_frequency(f_low);
    size_t idx_high = index_at_frequency(f_high);
    
    double energy = 0.0;
    for (size_t i = idx_low; i <= idx_high && i < data_.size(); ++i) {
        double mag = std::abs(data_[i]);
        energy += mag * mag;
    }
    return energy;
}

chart_spectrum_data::bearing_features chart_spectrum_data::extract_bearing_features(const bearing_freq_bands& bands) const {
    bearing_features features;
    
    // 总体水平
    features.overall_level = rms();
    
    // 故障频带水平
    features.bpfo_level = band_rms(bands.bpfo_low, bands.bpfo_high);
    features.bpfi_level = band_rms(bands.bpfi_low, bands.bpfi_high);
    features.bsf_level = band_rms(bands.bsf_low, bands.bsf_high);
    features.resonance_level = band_rms(bands.resonance_low, bands.resonance_high);
    
    // 谐波度
    auto peaks = band_peaks(bands.bpfo_low, bands.bpfo_high, 5);
    if (peaks.size() >= 2) {
        double fundamental = peaks[0];
        features.harmonicity = 0.0;
        for (size_t i = 1; i < peaks.size(); ++i) {
            double ratio = peaks[i] / fundamental;
            double deviation = std::abs(ratio - (i + 1));
            features.harmonicity += 1.0 / (1.0 + deviation);
        }
        features.harmonicity /= (peaks.size() - 1);
    }
    
    return features;
}
