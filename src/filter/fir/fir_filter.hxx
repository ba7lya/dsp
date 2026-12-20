// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file fir_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-09
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 有限长单位冲激响应滤波器
///
class fir_filter {
public:
    fir_filter(int taps = 0, double f1 = 0, double f2 = 0, char* type = "", char* window = "");
    ~fir_filter();

    std::vector<double> get_coefficients();

    double filter(double new_sample);

private:
    std::vector<double> low_pass_coefficient(int taps, double f);
    std::vector<double> high_pass_coefficient(int taps, double f);
    std::vector<double> band_pass_coefficient(int taps, double f1, double f2);
    std::vector<double> band_stop_coefficient(int taps, double f1, double f2);

    std::vector<double> window_hammig(int taps);
    std::vector<double> window_triangle(int taps);
    std::vector<double> window_hanning(int taps);
    std::vector<double> window_blackman(int taps);

    std::vector<double> h;       // FIR coefficients
    std::vector<double> samples; // FIR delay

    int idx;  // Round robin index
    int taps; // Number of taps of the filter
};

class fir_filter {
public:
    /// @brief 构造函数
    /// @param coeffs 滤波器系数
    fir_filter(const std::vector<double>& coeffs)
        : coefs_(coeffs)
        , delay_line_(coeffs.size(), 0.0)
        , curr_idx_(0) {
        if (coeffs.empty()) { throw std::invalid_argument("滤波器系数不能为空"); }
    }

    /// @brief 处理单个样本
    /// @param input 输入样本
    /// @return 输出样本
    double process(double input) {
        // 将新输入放入延迟线
        delay_line_[curr_idx_] = input;

        double output = 0.0;
        size_t index = curr_idx_;

        // 计算卷积和
        for (size_t i = 0; i < coefs_.size(); ++i) {
            output += coefs_[i] * delay_line_[index];

            // 循环延迟线
            if (index == 0) { index = coefs_.size(); /*回到末尾*/ }
            --index;
        }

        // 更新延迟线索引
        curr_idx_ = (curr_idx_ + 1) % coefs_.size();

        return output;
    }

    /// @brief 批量处理样本
    /// @param input 输入样本序列
    /// @return 输出样本序列
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(input.size());
        for (double sample : input) { output.push_back(process(sample)); }
        return output;
    }

    /// @brief 重置滤波器状态
    void reset() {
        std::fill(delay_line_.begin(), delay_line_.end(), 0.0);
        curr_idx_ = 0;
    }

    /// @brief 获取滤波器阶数
    /// @return 滤波器阶数
    size_t order() const { return coefs_.size() - 1; }

    /// @brief 获取抽头数量
    /// @return 抽头数量
    size_t get_tap_count() const { return coefs_.size(); }

private:
    std::vector<double> coefs_;      // 滤波器系数
    std::vector<double> delay_line_; // 延迟线（存储过去的输入）
    size_t curr_idx_;                // 延迟线中的当前位置
};

/// @brief Design a Nth order FIR filter with cut-off frequency cutoff using the window method.
/// @param N
/// @param cutoff
/// @return
std::vector<double> fir1(int N, double cutoff) {
    std::vector<double> a(N + 1), h = hamming(N + 1);
    for (int i = 0; i < length(a); i++) { a[i] = h[i] * sinc(cutoff * (i - N / 2.0)); }
    a /= sum(a);
    return a;
}

///
/// @brief FIR/MA filter class.
/// Implements FIR/MA filter functions as
/// \f[
/// y(n) = \sum_{k=0}^{M-1}{b_kx(n-k)}=b_0x(n)+b_1x(n-1)+...+b_{M-1}x(n-(M-1))
/// \f]
/// where M is the number of taps in the FIR filter. The filter order is M-1.
/// Adaptive update of filter is possible with LMS or NLMS algorithms.
///
template<class T1, class T2, class T3>
class fir_filter {
public:
    fir_filter() {}

    ~fir_filter() {}

    ///
    /// @brief Clears the internal states and pointer.
    ///
    void clear(void) {
        buf.zeros();
        cur_p = 0;
    }

    ///
    /// @brief Sets coefficients in FIR filter.
    /// The internal state and pointers are cleared
    /// @param _b Filter coefficients \f$ [b_0 ..b_{M-1}]^T \f$
    ///
    void set_coeffs(const arma::Mat<T2>& _b) {
        M = _b.n_elem;
        buf.set_size(M, 1);
        this->clear();
        b.set_size(M, 1);
        b = _b;
    }

    ///
    /// @brief Sets coefficients in FIR filter (col format)
    /// The internal state and pointers are cleared
    /// @param _b_col Filter coefficients \f$ [b_0 ..b_{M-1}]^T \f$
    ///
    void set_coeffs(const arma::Col<T2>& _b_col) {
        arma::Mat<T2> b_mat = arma::conv_to<arma::Mat<T2>>::from(_b_col);
        set_coeffs(b_mat);
    }

    ///
    /// @brief Get coefficients from FIR filter.
    /// @return b Filter coefficients \f$ [b_0 ..b_{M-1}]^T \f$
    ///
    arma::Col<T2> get_coeffs() { return arma::conv_to<arma::Col<T2>>::from(b); }

    ///
    /// @brief Updates coefficients in FIR filter without clearing the internal
    /// states.
    /// @param _b Filter coefficients \f$ [b_0 ..b_{M-1}] \f$
    ///
    void update_coeffs(const arma::Mat<T2>& _b) { b = _b; }

    ///
    /// @brief Filter operator.
    /// @return Filtered output
    /// @param in Input sample
    ///
    T3 operator()(const T1& in) {
        T3 out = 0;
        uint64_t p = 0;
        buf[cur_p] = in; // Insert new sample
        for (uint64_t m = cur_p; m < M; m++) {
            out += b[p++] * buf[m]; // Calc upper part
        }
        for (uint64_t m = 0; m < cur_p; m++) {
            out += b[p++] * buf[m]; // ... and lower
        }

        // Move insertion point
        if (cur_p == 0) { cur_p = M - 1; }
        else { cur_p--; }

        return out;
    }

    ///
    /// @brief Filter function.
    /// @return Filtered output
    /// @param in Input vector
    ///
    arma::Mat<T3> filter(const arma::Mat<T1>& in) {
        uint64_t sz = in.n_elem;
        arma::Mat<T3> out(sz, 1);
        for (uint64_t n = 0; n < sz; n++) { out[n] = this->operator()(in[n]); }
        return out;
    }

    arma::Col<T3> filter(const arma::Col<T1>& in) {
        arma::Mat<T1> in_col = arma::conv_to<arma::Mat<T1>>::from(in);
        return arma::conv_to<arma::Col<T3>>::from(filter(in_col));
    }

    ///
    /// @brief LMS Filter function setup.
    /// @param _N  Number of filter taps
    /// @param _mu Step size
    /// @param _L Block length
    ///
    void setup_lms(const uint64_t _N, const double _mu, const uint64_t _L = 1) {
        M = _N;
        mu = _mu;
        L = _L;
        buf.set_size(M, 1);
        buf.zeros();
        b.set_size(M, 1);
        b.zeros();
        K.set_size(M, 1);
        K.zeros();
        cur_p = 0;
        blk_ctr = 0;
        do_adapt = 1;
    }

    ///
    /// @brief LMS Filter update function
    ///
    ///  The LMS filter is updated as <br>
    ///  \f$ \mathbf{b(n)} = \mathbf{b(n-1)}+2\mu\mathbf{x(n)}err(n) \f$ <br>
    ///  where <br> \f$ err(n) = d(n)-\mathbf{b(n-1)^Tx(n)} \f$
    /// @param _err  Feedback error
    ///
    void lms_adapt(const T3 _err) {
        if (do_adapt) {
            // Reshape buf
            arma::Mat<T1> buf_tmp(M, 1);
            for (uint64_t m = 0; m < M; m++) { buf_tmp(m) = buf((cur_p + m + 1) % M); }

            // Accumulate
            K += _err * buf_tmp;

            // Block update
            if (blk_ctr++ % L == 0) {
                b += 2 * mu * K / double(L);
                K.zeros();
            }
        }
    }

    ///
    /// @brief NLMS Filter function setup.
    /// @param _N  Number of filter taps
    /// @param _mu Step size
    /// @param _c Regularization factor
    /// @param _L Block length
    ///
    void setup_nlms(const uint64_t _N, const double _mu, const T2 _c, const uint64_t _L = 1) {
        M = _N;
        mu = _mu;
        L = _L;
        c = _c;
        buf.set_size(M, 1);
        buf.zeros();
        b.set_size(M, 1);
        b.zeros();
        K.set_size(M, 1);
        K.zeros();
        cur_p = 0;
        blk_ctr = 0;
        do_adapt = 1;
    }

    ///
    /// @brief NLMS Filter update function
    ///
    ///  The NLMS filter is updated as <br>
    ///  \f$ \mathbf{b(n)} =
    ///  \mathbf{b(n-1)}+2\mu\frac{\mathbf{x(n)}err(n)}{c+\mathbf{x(n)^Tx(n)}} \f$
    ///  <br> where <br> \f$ err(n) = d(n)-\mathbf{b(n-1)^Tx(n)} \f$
    /// @param _err  Feedback error
    ///
    void nlms_adapt(const T3 _err) {
        if (do_adapt) {
            // Reshape buf
            arma::Mat<T1> buf_tmp(M, 1);
            for (uint64_t m = 0; m < M; m++) { buf_tmp(m) = buf((cur_p + m + 1) % M); }

            // Accumulate
            T1 S = c + arma::as_scalar(buf_tmp.t() * buf_tmp);
            K += _err * buf_tmp / S;

            // Block update
            if (blk_ctr++ % L == 0) {
                b += 2 * mu * K / double(L);
                K.zeros();
            }
        }
    }

    ///
    /// @brief LMS-Newton Filter function setup. (Affine Projection Algorithm)
    /// @param _N  Number of filter taps
    /// @param _mu Step size
    /// @param _c Regularization factor
    /// @param _L Block length
    ///
    void setup_newt(const uint64_t _N, const double _mu, const T2 _c, const uint64_t _L = 1) {
        M = _N;
        mu = _mu;
        L = _L;
        c = _c;
        buf.set_size(M, 1);
        buf.zeros();
        b.set_size(M, 1);
        b.zeros();
        K.set_size(M, 1);
        K.zeros();
        X_tpz.set_size(M, L);
        X_tpz.zeros();
        cur_p = 0;
        blk_ctr = 0;
        do_adapt = 1;
    }

    ///
    /// @brief LMS-Newton Filter update function
    ///
    ///  The LMS-Newton filter is updated as <br>
    ///  \f$ \mathbf{b(n)} =
    ///  \mathbf{b(n-1)}+2\mu\frac{\mathbf{x(n)}err(n)}{c+\mathbf{R_{xx}}} \f$
    ///  <br> where <br> \f$ err(n) = d(n)-\mathbf{b(n-1)^Tx(n)} \f$ <br> and \f$
    ///  \mathbf{R_{xx}} \f$ is the correlation matrix
    /// @param _err  Feedback error
    ///
    void newt_adapt(const T3 _err) {
        if (do_adapt) {
            // Reshape buf
            arma::Mat<T1> buf_tmp(M, 1);
            for (uint64_t m = 0; m < M; m++) { buf_tmp(m) = buf((cur_p + m + 1) % M); }

            // Accumulate in buf
            K += _err * buf_tmp;
            X_tpz.col(blk_ctr % L) = buf_tmp;

            // Block update
            if (blk_ctr++ % L == 0) {
                // Correlation matrix estimate
                arma::Mat<T1> Rxx = X_tpz * X_tpz.t() / L;
                arma::Mat<T1> I;
                I.eye(M, M);
                b += mu * pinv(Rxx + c * I) * K / L;
                K.zeros();
            }
        }
    }

    ///
    /// @brief RLS Filter function setup.
    /// @param _N  Number of filter taps
    /// @param _lmd Lambda
    /// @param _P0 Inverse corr matrix initializer
    ///
    void setup_rls(const uint64_t _N, const double _lmd, const double _P0) {
        M = _N;
        lmd = _lmd;
        L = 1;
        P.eye(M, M);
        P = _P0 * P;
        K.set_size(M, 1);
        K.zeros();
        buf.set_size(M, 1);
        buf.zeros();
        b.set_size(M, 1);
        b.zeros();
        cur_p = 0;
        do_adapt = 1;
    }

    ///
    /// @brief RLS Filter update function
    ///
    ///  The RLS filter is updated as <br>
    ///  \f$ \mathbf{b(n)} = \mathbf{b(n-1)}+\mathbf{Kx(n)}\f$ <br>
    ///  where <br>\f$ \mathbf{K} =\frac{\mathbf{Px}}{\lambda+\mathbf{x^TPx}} \f$
    ///  <br> and <br>\f$ \mathbf{P^+} =\frac{\mathbf{P^-+xP^-x^T }}{\lambda} \f$
    ///  <br>
    /// @param _err  Feedback error
    ///
    void rls_adapt(const T3 _err) {
        if (do_adapt) {
            // Reshape buf
            arma::Mat<T1> buf_tmp(M, 1);
            for (uint64_t m = 0; m < M; m++) { buf_tmp(m) = buf((cur_p + m + 1) % M); }

            // Update P
            T1 S = lmd + arma::as_scalar(buf_tmp.t() * P * buf_tmp);
            K = P * buf_tmp / S;
            P = (P - K * buf_tmp.t() * P) / lmd;

            // Update coeffs
            b = b + K * _err;
        }
    }

    ///
    /// @brief Kalman Filter function setup.
    /// @param _N  Number of filter taps
    /// @param _P0 Inverse corr matrix initializer
    /// @param _Q0 Process noise matrix initializer
    /// @param _R0 Measurement noise matrix initializer
    ///
    void setup_kalman(const uint64_t _N, const double _P0, const double _Q0, const double _R0) {
        M = _N;
        L = 1;
        P.eye(M, M);
        P = _P0 * P;
        q.eye(M, M);
        q = _Q0 * q;
        R.ones(1, 1);
        R = _R0 * R;
        K.set_size(M, 1);
        K.zeros();
        buf.set_size(M, 1);
        buf.zeros();
        b.set_size(M, 1);
        b.zeros();
        cur_p = 0;
        do_adapt = 1;
    }

    ///
    /// @brief Kalman Filter update function
    ///
    ///  The Kalman filter is updated as <br>
    ///  \f$ \mathbf{b(n)} = \mathbf{b(n-1)}+\mathbf{Kx(n)}\f$ <br>
    ///  where <br>\f$ \mathbf{K} =\frac{\mathbf{Px}}{R+\mathbf{x^TPx}} \f$ <br>
    ///  and <br>\f$ \mathbf{P^+} =\mathbf{P^-+xP^-x^T }+Q \f$ <br>
    /// @param _err  Feedback error
    ///
    void kalman_adapt(const T3 _err) {
        if (do_adapt) {
            // Reshape buf
            arma::Mat<T1> buf_tmp(M, 1);
            for (uint64_t m = 0; m < M; m++) { buf_tmp(m) = buf((cur_p + m + 1) % M); }

            // Innovation/error covariance
            T1 S = arma::as_scalar(R + buf_tmp.t() * P * buf_tmp);

            // Kalman gain
            K = P * buf_tmp / S;

            // Update coeffs/state
            b = b + K * _err;

            // Update estimate covariance
            P = P - K * buf_tmp.t() * P + q;
        }
    }

    ///
    /// @brief Get step size
    /// @return Step size mu
    ///
    double get_step_size(void) { return mu; }

    ///
    /// @brief Get P
    /// @return P
    ///
    arma::Mat<T1> get_p(void) { return P; }

    ///
    /// @brief Get K
    /// @return K
    ///
    arma::Mat<T1> get_k(void) { return K; }

    ///
    /// @brief Set step size
    /// @param _mu Step size mu
    ///
    void set_step_size(const double _mu) { mu = _mu; }

    ///
    /// @brief Start adapt
    ///
    void adapt_enable(void) { do_adapt = 1; }

    ///
    /// @brief Stop adapt
    ///
    void adapt_disble(void) { do_adapt = 0; }

private:
    // Ordinary FIR filter
    uint64_t M;        // Nr of filter taps
    uint64_t cur_p;    // Pointer to current sample in buffer
    arma::Mat<T1> buf; // Signal buffer
    arma::Mat<T2> b;   // Filter coefficients

    // Adaptive LMS FIR filter
    double mu;           // Adaptive filter step size
    uint64_t L;          // Adaptive filter block length
    uint64_t blk_ctr;    // Adaptive filter block length counter
    T2 c;                // Adaptive filter NLMS regulation const.
    arma::Mat<T1> P;     // Adaptive filter Inverse corr matrix (estimated accuracy)
    arma::Mat<T1> q;     // Adaptive filter Process noise
    arma::Mat<T1> R;     // Adaptive filter Measurement noise
    arma::Mat<T1> K;     // Adaptive filter gain vector
    double lmd;          // Adaptive filter RLS forgetting factor
    arma::Mat<T1> X_tpz; // Adaptive filter Toeplitz for Corr matrix calc.
    uint64_t do_adapt;   // Adaptive filter enable flag
};

///
/// @brief FIR lowpass design function.
/// FIR lowpassdesign using windows method (hamming window).
/// NB! Returns size M+1
/// @return b Filter coefficients \f$ [b_0 ..b_N] \f$
/// @param M Filter order
/// @param f0 Filter cutoff frequency in interval [0..1]
///
inline std::vector<double> fir1(const uint64_t M, const double f0) {
    std::vector<double> b(M + 1), h(M + 1);
    h = hamming(M + 1);
    for (uint64_t m = 0; m < M + 1; m++) { b[m] = f0 * h[m] * sinc(f0 * (m - M / 2.0)); }
    return b / arma::sum(b);
}

///
/// @brief FIR highpass design function.
/// FIR design using windows method (hamming window).
/// NB! Returns size M+1
/// @return b Filter coefficients \f$ [b_0 ..b_N] \f$
/// @param M Filter order (must be even)
/// @param f0 Filter cutoff frequency in interval [0..1]
///
inline std::vector<double> fir1_highpass(const uint64_t M, const double f0) {
    if (M % 2 != 0) { std::exception("Filter order must be even"); }
    std::vector<double> b(M + 1), h(M + 1);
    h = hamming(M + 1);
    for (uint64_t m = 0; m < M + 1; m++) {
        b[m] = h[m] * (sinc(m - M / 2.0) - f0 * sinc(f0 * (m - M / 2.0)));
    }

    // Scale
    std::complex<double> i(0, 1);
    double nrm;
    std::vector<double> fv = arma::regspace(0, double(M));
    nrm = abs(arma::sum(exp(-i * fv * PI) % b));

    return b / nrm;
}

///
/// @brief FIR bandpass design function.
/// FIR design using windows method (hamming window).
/// NB! Returns size M+1
/// @return b Filter coefficients \f$ [b_0 ..b_N] \f$
/// @param M Filter order
/// @param f0 Filter low cutoff frequency in interval [0..1]
/// @param f1 Filter high cutoff frequency in interval [0..1]
///
inline std::vector<double> fir1_bandpass(const uint64_t M, const double f0, const double f1) {
    if (f1 <= f0) { std::exception("Frequencies must be [0 < f0 < f1 < 1]"); }

    std::vector<double> b(M + 1), h(M + 1);
    h = hamming(M + 1);
    for (uint64_t m = 0; m < M + 1; m++) {
        b[m] = h[m] * (f1 * sinc(f1 * (m - M / 2.0)) - f0 * sinc(f0 * (m - M / 2.0)));
    }

    // Scale
    double fc = (f0 + f1) / 2;
    std::complex<double> i(0, 1);
    double nrm;
    std::vector<double> fv = arma::regspace(0, double(M));
    nrm = abs(arma::sum(exp(-i * fv * PI * fc) % b));

    return b / nrm;
}

///
/// @brief FIR bandstop design function.
/// FIR design using windows method (hamming window).
/// NB! Returns size M+1
/// @return b Filter coefficients \f$ [b_0 ..b_N] \f$
/// @param M Filter order (must be even)
/// @param f0 Filter low cutoff frequency in interval [0..1]
/// @param f1 Filter high cutoff frequency in interval [0..1]
///
inline std::vector<double> fir1_bandstop(const uint64_t M, const double f0, const double f1) {
    if (M % 2 != 0) { std::exception("Filter order must be even"); }
    if (f1 <= f0) { std::exception("Frequencies must be [0 < f0 < f1 < 1]"); }

    std::vector<double> b(M + 1), h(M + 1);
    h = hamming(M + 1);
    for (uint64_t m = 0; m < M + 1; m++) {
        b[m] = h[m]
             * (sinc(m - M / 2.0) - f1 * sinc(f1 * (m - M / 2.0)) + f0 * sinc(f0 * (m - M / 2.0)));
    }

    return b / arma::sum(b);
}

} // namespace ba7lya::dsp
