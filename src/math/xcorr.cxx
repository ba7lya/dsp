// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file xcorr.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#include "xcorr.hxx"

namespace ba7lya::dsp {

vec xcorr_old(const vec& x, const int max_lag, const std::string scaleopt) {
    vec out;
    xcorr_old(x, x, out, max_lag, scaleopt);
    return out;
}

vec xcorr(const vec& x, const int max_lag, const std::string scaleopt) {
    cvec out(2 * x.length() - 1); // Initial size does ont matter, it will get adjusted
    xcorr(to_cvec(x), to_cvec(x), out, max_lag, scaleopt, true);

    return real(out);
}

cvec xcorr(const cvec& x, const int max_lag, const std::string scaleopt) {
    cvec out(2 * x.length() - 1); // Initial size does ont matter, it will get adjusted
    xcorr(x, x, out, max_lag, scaleopt, true);

    return out;
}

vec xcorr(const vec& x, const vec& y, const int max_lag, const std::string scaleopt) {
    cvec out(2 * x.length() - 1); // Initial size does ont matter, it will get adjusted
    xcorr(to_cvec(x), to_cvec(y), out, max_lag, scaleopt, false);

    return real(out);
}

cvec xcorr(const cvec& x, const cvec& y, const int max_lag, const std::string scaleopt) {
    cvec out(2 * x.length() - 1); // Initial size does ont matter, it will get adjusted
    xcorr(x, y, out, max_lag, scaleopt, false);

    return out;
}

void xcorr(const vec& x, const vec& y, vec& out, const int max_lag, const std::string scaleopt) {
    cvec xx = to_cvec(x);
    cvec yy = to_cvec(y);
    cvec oo = to_cvec(out);
    xcorr(xx, yy, oo, max_lag, scaleopt, false);

    out = real(oo);
}

void xcorr_old(
    const vec& x,
    const vec& y,
    vec& out,
    const int max_lag,
    const std::string scaleopt
) {
    int m, n;
    double s_plus, s_minus, M_double, coeff_scale = 0.0;
    int M, N;

    M = x.size();
    M = std::max(x.size(), y.size());
    M_double = double(M);

    if (max_lag == -1) { N = std::max(x.size(), y.size()); }
    else { N = max_lag + 1; }

    out.set_size(2 * N - 1, false);

    it_assert(
        N <= std::max(x.size(), y.size()),
        "max_lag cannot be as large as, or larger than, the maximum length of x and y."
    );

    if (scaleopt == "coeff") { coeff_scale = std::sqrt(energy(x)) * std::sqrt(energy(y)); }

    for (m = 0; m < N; m++) {
        s_plus = 0;
        s_minus = 0;

        for (n = 0; n < M - m; n++) {
            s_minus += index_zero_pad(x, n) * index_zero_pad(y, n + m);
            s_plus += index_zero_pad(x, n + m) * index_zero_pad(y, n);
        }

        if (scaleopt == "none") {
            out(N + m - 1) = s_plus;
            out(N - m - 1) = s_minus;
        }
        else if (scaleopt == "biased") {
            out(N + m - 1) = s_plus / M_double;
            out(N - m - 1) = s_minus / M_double;
        }
        else if (scaleopt == "unbiased") {
            out(N + m - 1) = s_plus / double(M - m);
            out(N - m - 1) = s_minus / double(M - m);
        }
        else if (scaleopt == "coeff") {
            out(N + m - 1) = s_plus / coeff_scale;
            out(N - m - 1) = s_minus / coeff_scale;
        }
        else { it_error("Incorrect scaleopt specified."); }
    }
}

vec xcorr_old(const vec& x, const vec& y, const int max_lag, const std::string scaleopt) {
    vec out;
    xcorr_old(x, y, out, max_lag, scaleopt);
    return out;
}

// Correlation
void xcorr(
    const cvec& x,
    const cvec& y,
    cvec& out,
    const int max_lag,
    const std::string scaleopt,
    bool autoflag
) {
    int N = std::max(x.length(), y.length());

    // Compute the FFT size as the "next power of 2" of the input vector's length (max)
    int b = ceil_i(::log2(2.0 * N - 1));
    int fftsize = pow2i(b);

    int end = fftsize - 1;

    cvec temp2;
    if (autoflag == true) {
        // Take FFT of input vector
        cvec X = fft(zero_pad(x, fftsize));

        // Compute the abs(X).^2 and take the inverse FFT.
        temp2 = ifft(elem_mult(X, conj(X)));
    }
    else {
        // Take FFT of input vectors
        cvec X = fft(zero_pad(x, fftsize));
        cvec Y = fft(zero_pad(y, fftsize));

        // Compute the crosscorrelation
        temp2 = ifft(elem_mult(X, conj(Y)));
    }

    // Compute the total number of lags to keep. We truncate the maximum number of lags to N-1.
    int maxlag;
    if ((max_lag == -1) || (max_lag >= N)) { maxlag = N - 1; }
    else { maxlag = max_lag; }

    // Move negative lags to the beginning of the vector. Drop extra values from the FFT/IFFt
    if (maxlag == 0) {
        out.set_size(1, false);
        out = temp2(0);
    }
    else { out = concat(temp2(end - maxlag + 1, end), temp2(0, maxlag)); }

    // Scale data
    if (scaleopt == "biased") {
        // out = out / static_cast<double_complex>(N);
        out = out / static_cast<std::complex<double>>(N);
    }
    else if (scaleopt == "unbiased") {
        // Total lag vector
        vec lags = linspace(-maxlag, maxlag, 2 * maxlag + 1);
        cvec scale = to_cvec(static_cast<double>(N) - abs(lags));
        out /= scale;
    }
    else if (scaleopt == "coeff") {
        if (autoflag == true) { // Normalize by Rxx(0)
            out /= out(maxlag);
        }
        else { // Normalize by sqrt(Rxx(0)*Ryy(0))
            double rxx0 = sum(abs(elem_mult(x, x)));
            double ryy0 = sum(abs(elem_mult(y, y)));
            out /= std::sqrt(rxx0 * ryy0);
        }
    }
    else if (scaleopt == "none") {}
    else { it_warning("Unknow scaling option in XCORR, defaulting to <none> "); }
}

} // namespace ba7lya::dsp
