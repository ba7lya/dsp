// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file sigfun.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// \brief Covariance matrix calculation
///
/// Calculates the covariance matrix of the observations in the matrix \f$X\f$. Each
/// row is an observation and each column represents a variable.
///
/// The covariance is normalized with the number of observations \f$N\f$.
/// The mean value is removed before calculation.
///
/// Set is_zero_mean if X already has zero mean.
///
mat cov(const mat& X, bool is_zero_mean = false);

// vec cov(const vec &x, short order);

///
/// \brief Power spectrum calculation
/// Calculates the power spectrum using the Welch method and a Hanning window.
///
vec spectrum(const vec& v, int nfft = 256, int noverlap = 0);

///
/// \brief Power spectrum calculation
/// Calculates the power spectrum using using the Welch method and the supplied window w.
///
vec spectrum(const vec& v, const vec& w, int noverlap = 0);

///
/// \brief Power spectrum calculation of a filter
/// Calculates the power spectrum of a filter with transfer function a(z)
///
vec filter_spectrum(const vec& a, int nfft = 256);

///
/// \brief Power spectrum calculation of a filter
/// Calculates the power spectrum of a filter with transfer function a(z)/b(z)
///
vec filter_spectrum(const vec& a, const vec& b, int nfft = 256);

} // namespace ba7lya::dsp
