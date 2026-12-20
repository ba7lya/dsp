// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file filter_design.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>
#include <itpp/base/vec.h>
#include <itpp/itexports.h>

namespace ba7lya::dsp {

///
/// @brief Polynomial Stabilization.
/// @details Stabilizes the polynomial transfer function by replacing all roots outside the unit
/// cirlce with their reflection inside the unit circle.
///
void polystab(const vec& a, vec& out) {
    cvec r;
    roots(a, r);
    for (int i = 0; i < r.size(); i++) {
        if (abs(r(i)) > 1) { r(i) = std::complex<double>(1.0) / conj(r(i)); }
    }
    out = real(std::complex<double>(a(0)) * poly(r));
}

inline vec polystab(const vec& a) {
    vec temp;
    polystab(a, temp);
    return temp;
}

void polystab(const cvec& a, cvec& out) {
    cvec r;
    roots(a, r);
    for (int i = 0; i < r.size(); i++) {
        if (abs(r(i)) > 1) { r(i) = std::complex<double>(1.0) / conj(r(i)); }
    }
    out = a(0) * poly(r);
}

inline cvec polystab(const cvec& a) {
    cvec temp;
    polystab(a, temp);
    return temp;
}

///
/// @brief Frequency response of filter.
///
/// @details Calculates the N-point frequency response of the supplied digital filter over the
/// frequencies w. If w is not given the response is evaluated over the range 0 to \f$\pi\f$ with N
/// values. The default value of N is 512.
///
/// If w is supplied polyval() is used. Otherwise the calculation is based on the fft.
///
void freqz(const cvec& b, const cvec& a, const int N, cvec& h, vec& w);
cvec freqz(const cvec& b, const cvec& a, const int N = 512);
cvec freqz(const cvec& b, const cvec& a, const vec& w);

void freqz(const vec& b, const vec& a, const int N, cvec& h, vec& w);
cvec freqz(const vec& b, const vec& a, const int N = 512);
cvec freqz(const vec& b, const vec& a, const vec& w);

///
/// @brief Calculate autocorrelation from the specified frequency-response (suitable for filter
/// design)
///
/// @details Calculates the autocorrelation function of size N corresponding to the specified
/// frequency response. Useful as a first step in designing filters.
///
/// The vectors f and m is the frequency response. The frequencies should be between 0 and 1.0
/// (equal to half the sample rate) in increasing order. Both 0.0 and 1.0 must be included. The
/// frequency response is upsampled to 512 points and the autocorrelation is ifft of the power
/// magnitude response of the upsampled frequency response.
///
void filter_design_autocorrelation(const int N, const vec& f, const vec& m, vec& R);

///
/// @brief Estimation of AR-part in an ARMA model given the autocorrelation.
///
/// @details Estimates the AR-part of an ARMA model from the given autocorrelation. The AR part is
/// of order n. The overdetermined modified Yule-Walker equations are used.
///
/// If \f$N>n\f$ then the system is overdetermined and a least squares solution is used.
/// As a rule of thumb use \f$N = 4 n\f$
///
/// The parameter m is the order of the MA-part such that \f$R(k) = 0, \forall \|k\| > m\f$.
///
/// The supplied autocorrelation should at least be of size N.
///
/// References:
/// Stoica and Moses, Introduction to spectral analysis, Prentice Hall, 1997.
///
void modified_yule_walker(const int m, const int n, const int N, const vec& R, vec& a);

///
/// @brief Estimation of ARMA model given the autocorrelation
///
/// @details Estimates an ARMA model from the given autocorrelation.
/// The AR part is of order n and the MA part is of order m.
///
/// The AR part (the denominator) is calcuated using the modified Yule-Walker equations. The
/// the MA part (the nominator) is calculated by calculating the inverse magnitude spectrum using
/// FFTs of size 512 which is an AR-system. This AR-system is then solved using the Levinson-Durbin
/// algorithm.
///
/// The supplied autocorrelation is windowed using a Hamming window of size \f$2(m+n)\f$ and hence
/// should at least be of that size.
///
/// References:
/// [1] Stoica and Moses, Introduction to spectral analysis, Prentice Hall, 1997.
/// [2] B. Friedlander and B. Porat, The modified Yule-Walker method of ARMA spectral estimation,
/// IEEE Trans. Aerospace and Electronic Systems, Vol. AES-20, No. 2, pp. 158--173, March 1984.
///
void arma_estimator(const int m, const int n, const vec& R, vec& b, vec& a);

///
/// @brief ARMA filter design using a least-squares fit to the specified frequency-response.
///
/// @details The arma_estimator() function is used to calculate the a and b coefficients.
///
/// The vectors f and m is the frequency response. The frequencies should be between 0 and 1.0
/// (equal to half the sample rate) in increasing order. Both 0.0 and 1.0 must be included. The
/// filter_design_autocorrelation() fucnction is used to interpolate the frequency response and
/// calculate the corresponding autocorrelation.
///
/// Observe: this function will not always give exactly the same result as the matlab yulewalk
/// function.
///
void yulewalk(const int N, const vec& f, const vec& m, vec& b, vec& a);

} // namespace ba7lya::dsp
