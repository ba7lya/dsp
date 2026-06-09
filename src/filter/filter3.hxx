///
/// @file filter2.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// Filter design functions
///

////////////////////////////////////////////////////////////////////////////////////////////
/// \brief Fractional delay function.
/// Fractional delay filter design using windowed sinc method.
/// Actual delay is M/2+fd samples for even nr of taps and (M-1)/2+fd for odd nr of taps
/// Best performance if -1 < fd < 1
/// @param M Filter length
/// @param fd Fractional delay
////////////////////////////////////////////////////////////////////////////////////////////
arma_inline arma::vec fd_filter(const arma::uword M, double fd) {
    arma::vec h(M);
    arma::vec w = blackmanharris(M);
    if (M % 2 == 1) {
        fd = fd - 0.5; // Offset for odd nr of taps
    }
    for (arma::uword m = 0; m < M; m++) { h(m) = w(m) * sinc(m - M / 2.0 - fd); }
    h = h / arma::sum(h); // Normalize gain

    return h;
}

////////////////////////////////////////////////////////////////////////////////////////////
/// \brief Frequency response function.
/// Calculates the frequency response
/// @param b FIR/MA filter coefficients
/// @param a IIR/AR filter coefficients
/// @param K Number of evaluation points, Default 512
////////////////////////////////////////////////////////////////////////////////////////////
arma_inline arma::cx_vec freq(const arma::vec b, const arma::vec a, const arma::uword K = 512) {
    arma::cx_vec h(K);
    arma::uword M = b.size();
    arma::uword N = a.size();
    std::complex<double> b_tmp, a_tmp, i(0, 1);
    for (arma::uword k = 0; k < K; k++) {
        b_tmp = std::complex<double>(b(0), 0);
        for (arma::uword m = 1; m < M; m++) {
            b_tmp += b(m) * (cos(m * PI * k / K) - i * sin(m * PI * k / K));
        }
        a_tmp = std::complex<double>(a(0), 0);
        for (arma::uword n = 1; n < N; n++) {
            a_tmp += a(n) * (cos(n * PI * k / K) - i * sin(n * PI * k / K));
        }
        h(k) = b_tmp / a_tmp;
    }
    return h;
}

////////////////////////////////////////////////////////////////////////////////////////////
/// \brief Frequency magnitude response function.
/// Calculates the frequency magnitude response
/// @param b FIR/MA filter coefficients
/// @param a IIR/AR filter coefficients
/// @param K Number of evaluation points, Default 512
////////////////////////////////////////////////////////////////////////////////////////////
arma_inline arma::vec freqz(const arma::vec b, const arma::vec a, const arma::uword K = 512) {
    arma::cx_vec f = freq(b, a, K);
    return abs(f);
}

////////////////////////////////////////////////////////////////////////////////////////////
/// \brief Frequency phase response function.
/// Calculates the frequency phase response
/// @param b FIR/MA filter coefficients
/// @param a IIR/AR filter coefficients
/// @param K Number of evaluation points, Default 512
////////////////////////////////////////////////////////////////////////////////////////////
arma_inline arma::vec phasez(const arma::vec b, const arma::vec a, const arma::uword K = 512) {
    arma::cx_vec f = freq(b, a, K);
    return angle(f);
}

} // namespace ba7lya::dsp
