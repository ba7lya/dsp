///
/// @file features.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-12-19
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>

#include "common.hxx"
#include "config.hxx"

namespace ba7lya::dsp::features {

///
/// @brief Represents the input data for feature extraction functions.
/// @details The Input structure holds both the original signal (`timedata`) and its precomputed
/// `spectrum`. The `spectrum` is typically computed via the discrete Fourier transform (DFT) of the
/// signal, which may be windowed or zero-padded before transformation.
///
struct Input {
    /// Sampling rate in Hz.
    float samplerate;
    /// Time-domain signal (typically in volts).
    std::span<const float> timedata;
    /// One-sided spectrum of `timedata`.
    std::span<const std::complex<float>> spectrum;
    /// Optional fingerprint for caching.
    std::optional<std::size_t> fingerprint;
};

/// Compute the feature *peak-amplitude*.
DSP_EXPORT float peak_amplitude(Env& env, Input input);

/// Compute the feature *energy*.
DSP_EXPORT float energy(Env& env, Input input);

/// Compute the feature *rms*.
DSP_EXPORT float rms(Env& env, Input input);

/// Compute the feature *crest-factor*.
DSP_EXPORT float crest_factor(Env& env, Input input);

/// Compute the feature *impulse-factor*.
DSP_EXPORT float impulse_factor(Env& env, Input input);

/// Compute the feature *clearance-factor*.
DSP_EXPORT float clearance_factor(Env& env, Input input);

/// Compute the feature *shape-factor*.
DSP_EXPORT float shape_factor(Env& env, Input input);

/// Compute the feature *skewness*.
DSP_EXPORT float skewness(Env& env, Input input);

/// Compute the feature *kurtosis*.
DSP_EXPORT float kurtosis(Env& env, Input input);

/// Compute the feature *zero-crossing-rate*.
DSP_EXPORT float zero_crossing_rate(Env& env, Input input);

/// Compute the feature *partial-power*.
DSP_EXPORT float partial_power(Env& env, Input input, float fmin, float fmax);

/// Compute the feature *spectral-peak-frequency*.
DSP_EXPORT float spectral_peak_frequency(Env& env, Input input);

/// Compute the feature *spectral-centroid*.
DSP_EXPORT float spectral_centroid(Env& env, Input input);

/// Compute the feature *spectral-variance*.
DSP_EXPORT float spectral_variance(Env& env, Input input);

/// Compute the feature *spectral-skewness*.
DSP_EXPORT float spectral_skewness(Env& env, Input input);

/// Compute the feature *spectral-kurtosis*.
DSP_EXPORT float spectral_kurtosis(Env& env, Input input);

/// Compute the feature *spectral-rolloff*.
DSP_EXPORT float spectral_rolloff(Env& env, Input input, float rolloff);

/// Compute the feature *spectral-entropy*.
DSP_EXPORT float spectral_entropy(Env& env, Input input);

/// Compute the feature *spectral-flatness*.
DSP_EXPORT float spectral_flatness(Env& env, Input input);

} // namespace ba7lya::dsp::features
