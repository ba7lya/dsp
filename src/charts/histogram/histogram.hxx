// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file histogram.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Histogram
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/mat.h>

namespace ba7lya::dsp {

///
/// @brief Histogram computation class
/// @details The Histogram class counts the number of observations of arbitrary numerical types that
/// fall into specified bins. Centers of the leftmost and rightmost bin along with a total number of
/// bins are passed to a histogram object as constructor parameters. Histogram counters are updated
/// when calling update() method. It is possible to access bin counters and bin interval parameters
/// for all bins at once or separately for each bin.
///
template<typename T>
class histogram {
public:
    /// @brief Constructs histogram with 100 bins spanning values from 0 to 99 by default.
    histogram(T from = T(0), T to = T(99), int n_bins = 100);
    ~histogram() {};

    void setup(T from, T to, int n_bins);

    void update(T value);
    void update(vec<T> values);
    void update(Mat<T> values);

    /// @brief Bins reset, so accumulation can be restarted
    void reset() {
        trials_cnt = 0;
        bins.zeros();
    };

    /// @brief Access to single bin counter
    int get_bin(int ix) const { return bins(ix); };

    /// @brief Access to histogram as a vector
    ivec get_bins() const { return bins; };

    /// @brief Access to bin center values (all bins)
    vec<T> get_bin_centers() const { return center_vals; };

    /// @brief Access to bin center (single bin)
    T get_bin_center(int ix) const { return center_vals(ix); };

    /// @brief Access to left boundary of bin intervals (all bins)
    vec<T> get_bin_lefts() const { return lo_vals; };

    /// @brief Access to left boundary of single bin
    T get_bin_left(int ix) const { return lo_vals(ix); };

    /// @brief Access to right boundary of bin intervals (all bins)
    vec<T> get_bin_rights() const { return hi_vals; };

    /// @brief Access to right boundary of single bin
    T get_bin_right(int ix) const { return hi_vals(ix); };

    /// @brief Experimental Probability Density Function (PDF) computation
    vec get_pdf() const;
    /// @brief Experimental Cumulative Density Function (CDF) computation
    vec get_cdf() const;

    /// @brief Current number of bins
    int bins_num() const { return num_bins; };

    /// @brief Current trials counter
    int trials_num() const { return trials_cnt; };

private:
    int num_bins;       // Number of bins
    T step;             // Step between bins
    vec<T> lo_vals;     // Low boundaries of histogram bins
    vec<T> hi_vals;     // Upper boundaries of histogram bins
    vec<T> center_vals; // Bin centers
    ivec bins;          // Bins storage
    int trials_cnt;     // Number of processed samples
};

template<class T>
inline histogram<T>::histogram(T from, T to, int n_bins) {
    setup(from, to, n_bins);
}

template<class T>
inline void histogram<T>::setup(T from, T to, int n_bins) {
    num_bins = n_bins;
    lo_vals.set_size(n_bins);
    hi_vals.set_size(n_bins);
    center_vals.set_size(n_bins);
    bins.set_size(n_bins);
    trials_cnt = 0;
    step = (to - from) / (num_bins - 1);
    center_vals = linspace(from, to, num_bins);
    lo_vals = center_vals - step / 2;
    hi_vals = center_vals + step / 2;
    reset();
}

template<class T>
inline void histogram<T>::update(T value) {
    // search for the corresponding bin using dichotomy approach
    int start = 0;
    int end = num_bins - 1;
    int test = (start + end) / 2;

    while (start < end) {
        if (value < lo_vals(test)) { end = test - 1; }
        else if (value >= hi_vals(test)) { start = test + 1; }
        else { break; }
        test = (start + end) / 2;
    };

    bins(test)++;
    trials_cnt++;
}

template<class T>
inline void histogram<T>::update(vec<T> values) {
    for (int i = 0; i < values.length(); i++) { update(values(i)); }
}

template<class T>
inline void histogram<T>::update(Mat<T> values) {
    for (int i = 0; i < values.rows(); i++) {
        for (int j = 0; j < values.cols(); j++) { update(values(i, j)); }
    }
}

template<class T>
inline vec histogram<T>::get_pdf() const {
    vec pdf(num_bins);
    for (int j = 0; j < num_bins; j++) { pdf(j) = static_cast<double>(bins(j)) / trials_cnt; }
    return pdf;
}

template<class T>
inline vec histogram<T>::get_cdf() const {
    ivec tmp = cumsum(bins);
    vec cdf(num_bins);
    for (int j = 0; j < num_bins; j++) { cdf(j) = static_cast<double>(tmp(j)) / trials_cnt; }
    return cdf;
}

} // namespace ba7lya::dsp
