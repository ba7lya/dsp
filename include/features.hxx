// SPDX-License-Identifier: MIT

///
/// @file features.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-19
/// @copyright Copyright (c) 2026
///

#ifndef BA7LYA_DSP_FEATURES_HXX
#define BA7LYA_DSP_FEATURES_HXX

#include <complex>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>

#include "common.hxx"
#include "config.hxx"

namespace ba7lya::dsp {

///
/// @brief Represents the input data for feature extraction functions.
/// @details The feature_input structure holds both the original signal (`timedata_`) and its
/// precomputed `spectrum_`. The `spectrum_` is typically computed via the discrete Fourier
/// transform (DFT) of the signal, which may be windowed or zero-padded before transformation.
///
struct feature_input {
    /// Sampling rate in Hz.
    float samplerate_ = 0.0F;
    /// Time-domain signal (typically in volts).
    std::span<const float> timedata_;
    /// One-sided spectrum of `timedata_`.
    std::span<const std::complex<float>> spectrum_;
    /// Optional fingerprint for caching.
    std::optional<std::size_t> fingerprint_;
};

/// Compute the feature *peak-amplitude*.
DSP_EXPORT float peak_amplitude(const environment& env, feature_input input);

/// Compute the feature *energy*.
DSP_EXPORT float energy(const environment& env, feature_input input);

/// Compute the feature *rms*.
DSP_EXPORT float rms(const environment& env, feature_input input);

/// Compute the feature *crest-factor*.
DSP_EXPORT float crest_factor(const environment& env, feature_input input);

/// Compute the feature *impulse-factor*.
DSP_EXPORT float impulse_factor(const environment& env, feature_input input);

/// Compute the feature *clearance-factor*.
DSP_EXPORT float clearance_factor(const environment& env, feature_input input);

/// Compute the feature *shape-factor*.
DSP_EXPORT float shape_factor(const environment& env, feature_input input);

/// Compute the feature *skewness*.
DSP_EXPORT float skewness(const environment& env, feature_input input);

/// Compute the feature *kurtosis*.
DSP_EXPORT float kurtosis(const environment& env, feature_input input);

/// Compute the feature *zero-crossing-rate*.
DSP_EXPORT float zero_crossing_rate(const environment& env, feature_input input);

/// Compute the feature *partial-power*.
DSP_EXPORT float partial_power(const environment& env, feature_input input, float fmin, float fmax);

/// Compute the feature *spectral-peak-frequency*.
DSP_EXPORT float spectral_peak_frequency(const environment& env, feature_input input);

/// Compute the feature *spectral-centroid*.
DSP_EXPORT float spectral_centroid(const environment& env, feature_input input);

/// Compute the feature *spectral-variance*.
DSP_EXPORT float spectral_variance(const environment& env, feature_input input);

/// Compute the feature *spectral-skewness*.
DSP_EXPORT float spectral_skewness(const environment& env, feature_input input);

/// Compute the feature *spectral-kurtosis*.
DSP_EXPORT float spectral_kurtosis(const environment& env, feature_input input);

/// Compute the feature *spectral-rolloff*.
DSP_EXPORT float spectral_rolloff(const environment& env, feature_input input, float rolloff);

/// Compute the feature *spectral-entropy*.
DSP_EXPORT float spectral_entropy(const environment& env, feature_input input);

/// Compute the feature *spectral-flatness*.
DSP_EXPORT float spectral_flatness(const environment& env, feature_input input);

} // namespace ba7lya::dsp

#endif // BA7LYA_DSP_FEATURES_HXX
