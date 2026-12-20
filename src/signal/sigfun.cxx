// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file sigfun.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#include "sigfun.hxx"

#include <cassert>
#include <itpp/base/converters.h>
#include <itpp/base/matfunc.h>
#include <itpp/base/math/elem_math.h>
#include <itpp/base/specmat.h>
#include <itpp/signal/sigfun.h>
#include <itpp/signal/transforms.h>
#include <itpp/signal/window.h>
#include <itpp/stat/misc_stat.h>

namespace ba7lya::dsp {

mat cov(const mat& X, bool is_zero_mean) {
    int d = X.cols(), n = X.rows();
    mat R(d, d), m2(n, d);
    vec tmp;

    R = 0.0;

    if (!is_zero_mean) {
        // compute and remove mean
        for (int i = 0; i < d; i++) {
            tmp = X.get_col(i);
            m2.set_col(i, tmp - mean(tmp));
        }

        // calc corr matrix
        for (int i = 0; i < d; i++) {
            for (int j = 0; j <= i; j++) {
                for (int k = 0; k < n; k++) { R(i, j) += m2(k, i) * m2(k, j); }
                R(j, i) = R(i, j); // when i=j this is unnecassary work
            }
        }
    }
    else {
        // calc corr matrix
        for (int i = 0; i < d; i++) {
            for (int j = 0; j <= i; j++) {
                for (int k = 0; k < n; k++) { R(i, j) += X(k, i) * X(k, j); }
                R(j, i) = R(i, j); // when i=j this is unnecassary work
            }
        }
    }
    R /= n;

    return R;
}

vec spectrum(const vec& v, int nfft, int noverlap) {
    assert(pow2i(levels2bits(nfft)) == nfft, "nfft must be a power of two in spectrum()!");

    vec P(nfft / 2 + 1), w(nfft), wd(nfft);

    P = 0.0;
    w = hanning(nfft);
    double w_energy = nfft == 1 ? 1 : (nfft + 1) * .375; // Hanning energy

    if (nfft > v.size()) {
        P = sqr(abs(fft(to_cvec(elem_mult(zero_pad(v, nfft), w)))(0, nfft / 2)));
        P /= w_energy;
    }
    else {
        int k = (v.size() - noverlap) / (nfft - noverlap), idx = 0;
        for (int i = 0; i < k; i++) {
            wd = elem_mult(v(idx, idx + nfft - 1), w);
            P += sqr(abs(fft(to_cvec(wd))(0, nfft / 2)));
            idx += nfft - noverlap;
        }
        P /= k * w_energy;
    }

    P.set_size(nfft / 2 + 1, true);
    return P;
}

vec spectrum(const vec& v, const vec& w, int noverlap) {
    int nfft = w.size();
    assert(
        pow2i(levels2bits(nfft)) == nfft,
        "The window size must be a power of two in spectrum()!"
    );

    vec P(nfft / 2 + 1), wd(nfft);

    P = 0.0;
    double w_energy = energy(w);

    if (nfft > v.size()) {
        P = sqr(abs(fft(to_cvec(elem_mult(zero_pad(v, nfft), w)))(0, nfft / 2)));
        P /= w_energy;
    }
    else {
        int k = (v.size() - noverlap) / (nfft - noverlap), idx = 0;
        for (int i = 0; i < k; i++) {
            wd = elem_mult(v(idx, idx + nfft - 1), w);
            P += sqr(abs(fft(to_cvec(wd))(0, nfft / 2)));
            idx += nfft - noverlap;
        }
        P /= k * w_energy;
    }

    P.set_size(nfft / 2 + 1, true);
    return P;
}

vec filter_spectrum(const vec& a, int nfft) {
    vec s = sqr(abs(fft(to_cvec(a), nfft)));
    s.set_size(nfft / 2 + 1, true);
    return s;
}

vec filter_spectrum(const vec& a, const vec& b, int nfft) {
    vec s = sqr(abs(elem_div(fft(to_cvec(a), nfft), fft(to_cvec(b), nfft))));
    s.set_size(nfft / 2 + 1, true);
    return s;
}

} // namespace ba7lya::dsp
