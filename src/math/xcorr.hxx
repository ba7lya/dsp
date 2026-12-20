// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file xcorr.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief cross-correlation calculation
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#pragma once

#include <string>

namespace ba7lya::dsp {

///
/// @brief Cross-correlation calculation
/// @details
/// \c z=xcorr(x,y,max_lag), where \a x and \a y are length \a M vectors \a (M>1), returns the
/// length \c 2*max_lag+1 cross-correlation sequence \a z. (lags: \c -max_lag,...,0,...,max_lag)
///
/// For \c max_lag=-1 the cross-correlation sequence is of length \c 2*M-1, i.e., the
/// cross-correlation for all possible lags.
///
/// Scaling options \a scaleopt:
/// \arg \a none \c => No scaling of the cross-correlation vector
/// \arg \a biased \c => Scales the cross-correlation vector by \c 1/M
/// \arg \a unbiased \c => Scales the cross-correlation vector by \c 1/(M-abs(lag))
/// \arg \a coeff \c => Normalises the cross-correlation to 1 for zero lag.
///
/// \note \c max_lag \c <= \c M-1
/// \note If \c x and \c y are of different length, the shortest one is zero-padded
///
/// \param x (Input) Vector of samples
/// \param y (Input) Vector of samples
/// \param out (Output) The cross correlation between \a x and \a y.
/// \param max_lag (Input) Maximum lag for which the cross-correlation is calculated. The output
/// vector is of size \c 2*maxlag+1.
///   Default value: \c max_lag=-1 calculates the cross-correlations for all possible lags
/// \param scaleopt (Input) Indicates how the cross-correlation function should be scaled. Default
/// value: \c "none" indicates that no scaling is done
///
void xcorr_old(
    const vec& x,
    const vec& y,
    vec& out,
    const int max_lag = -1,
    const std::string scaleopt = "none"
);
void xcorr(
    const vec& x,
    const vec& y,
    vec& out,
    const int max_lag = -1,
    const std::string scaleopt = "none"
);

///
/// \brief Cross-correlation calculation
///
/// \c z=xcorr(x,y,max_lag), where \a x and \a y are length \a M vectors \a (M>1), returns the
/// length \c 2*max_lag+1 cross-correlation sequence \a z. (lags: \c -max_lag,...,0,...,max_lag)
///
/// For \c max_lag=-1 the cross-correlation sequence is of length \c 2*M-1, i.e., the
/// cross-correlation for all possible lags.
///
/// Scaling options \a scaleopt:
/// \arg \a none \c => No scaling of the cross-correlation vector
/// \arg \a biased \c => Scales the cross-correlation vector by \c 1/M
/// \arg \a unbiased \c => Scales the cross-correlation vector by \c 1/(M-abs(lag))
/// \arg \a coeff \c => Normalises the cross-correlation to 1 for zero lag.
///
/// \note \c max_lag \c <= \c M-1
/// \note If \c x and \c y are of different length, the shortest one is zero-padded
///
/// \param x (Input) Vector of samples
/// \param y (Input) Vector of samples
/// \param max_lag (Input) Maximum lag for which the cross-correlation is calculated. The output
/// vector is of size \c 2*maxlag+1. Default value: \c max_lag=-1 calculates the cross-correlations
/// for all possible lags
/// \param scaleopt (Input) Indicates how the cross-correlation function should be scaled. Default
/// value: \c "none" indicates that no scaling is done
/// \returns The cross correlation between \a x and \a y.
///
vec xcorr_old(
    const vec& x,
    const vec& y,
    const int max_lag = -1,
    const std::string scaleopt = "none"
);
vec xcorr(const vec& x, const vec& y, const int max_lag = -1, const std::string scaleopt = "none");

///
/// \brief Cross Correlation
/// \code r = xcorr(x,y) \endcode returns the cross-correlation vector \b r.
///
cvec xcorr(
    const cvec& x,
    const cvec& y,
    const int max_lag = -1,
    const std::string scaleopt = "none"
);

///
/// \brief Auto-correlation calculation
///
/// \c z=xcorr(x,max_lag), where \a x and is a length \a M vector \a (M>1), returns the length \c
/// 2*max_lag+1 auto-correlation sequence \a z. (lags: \c -max_lag,...,0,...,max_lag)
///
/// For \c max_lag=-1 the auto-correlation sequence is of length \c 2*M-1, i.e., the cross
/// correlation for all possible lags.
///
/// Scaling options \a scaleopt:
/// \arg \a none \c => No scaling of the auto-correlation vector
/// \arg \a biased \c => Scales the auto-correlation vector by \c 1/M
/// \arg \a unbiased \c => Scales the auto-correlation vector by \c 1/(M-abs(lag))
/// \arg \a coeff \c => Normalises the auto-correlation so that \c acf(x)=1 for zero lag.
///
/// \note \c max_lag \c <= \c M-1
///
/// \param x (Input) Vector of samples
/// \param max_lag (Input) Maximum lag for which the auto-correlation is calculated. The output
/// vector is of size \c 2*maxlag+1. Default value \c max_lag=-1 calculates the auto-correlations
/// for all possible lags.
/// \param scaleopt (Input) Indicates how the auto-correlation function should be scaled.
/// Default value: \c "none" indicates that no scaling is done.
/// \returns The auto-correlation of \a x.
///
vec xcorr_old(const vec& x, const int max_lag = -1, const std::string scaleopt = "none");
vec xcorr(const vec& x, const int max_lag = -1, const std::string scaleopt = "none");

///
/// \brief Cross Correlation
/// \code r = xcorr(x) \endcode returns the auto-correlation vecotr \b r.
///
cvec xcorr(const cvec& x, const int max_lag = -1, const std::string scaleopt = "none");

///
/// \brief Cross Correlation
/// \code xcorr(x,y,out) \endcode Computes the cross-correlatin and returns in vector \b out
///
void xcorr(
    const cvec& x,
    const cvec& y,
    cvec& out,
    const int max_lag = -1,
    const std::string scaleopt = "none",
    bool autoflag = true
);

} // namespace ba7lya::dsp
