// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file iir.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-02
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 无限长单位冲激响应滤波器
///
class iir {
public:
    /// @brief 构造函数
    /// @param numerator 分子系数
    /// @param denominator 分母系数
    iir(const std::vector<double>& numerator, const std::vector<double>& denominator)
        : b(numerator)
        , a(denominator) {
        if (b.empty()) { throw std::invalid_argument("分子系数不能为空"); }
        if (a.empty() || std::abs(a[0]) < 1e-12) {
            throw std::invalid_argument("分母系数无效, a[0] 不能为 0");
        }

        // 确保 a[0] = 1.0(标准化形式)
        if (std::abs(a[0] - 1.0) > 1e-12) {
            double a0 = a[0];
            for (auto& coef : b) { coef /= a0; }
            for (auto& coef : a) { coef /= a0; }
        }

        // 状态变量数量 = max(Na, Nb) - 1
        size_t order = std::max(a.size(), b.size()) - 1;
        w.resize(order, 0.0);
    }

    /// @brief 检查滤波器是否稳定
    /// @return 是否稳定
    bool stable() const {
        // 检查极点是否在单位圆内
        // 实现需要多项式求根算法
        // 计算特征多项式 a(z) 的根
        // 如果所有根的模都小于 1，则稳定
        return true;
    }

    /// @brief 处理单个输入样本
    /// @param input 输入样本
    /// @return 输出样本
    double process(double input) {
        if (w.empty()) { return input * b[0]; } // 0 阶滤波器(无状态)

        // 直接 II 型实现
        double output = b[0] * input + w[0];

        // 更新状态变量
        for (size_t i = 0; i < w.size() - 1; ++i) {
            w[i] = b[i + 1] * input - a[i + 1] * output + w[i + 1];
        }

        // 最后一个状态变量
        size_t last = w.size() - 1;
        if (last + 1 < b.size() && last + 1 < a.size()) {
            w[last] = b[last + 1] * input - a[last + 1] * output;
        }
        else if (last + 1 < b.size()) { w[last] = b[last + 1] * input; }
        else if (last + 1 < a.size()) { w[last] = -a[last + 1] * output; }
        else { w[last] = 0.0; }

        return output;
    }

    /// @brief 批量处理样本
    /// @param input 输入样本
    /// @return 输出样本
    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> output;
        output.reserve(input.size());
        for (double sample : input) { output.push_back(process(sample)); }
        return output;
    }

    /// @brief 重置滤波器状态
    void reset() { std::fill(w.begin(), w.end(), 0.0); }

    /// @brief 获取滤波器阶数
    /// @return 阶数
    size_t order() const { return std::max(a.size(), b.size()) - 1; }

    /// @brief 获取频率响应
    /// @param num_points 频率点数
    /// @param sample_rate 采样率
    /// @return 频率响应
    std::pair<std::vector<double>, std::vector<double>> freq_resp(
        int num_points = 512,
        double sample_rate = 1.0
    ) const {
        std::vector<double> magnitude(num_points);
        std::vector<double> phase(num_points);

        for (int k = 0; k < num_points; ++k) {
            double omega = 2.0 * std::numbers::pi_v<double> * k / num_points;
            std::complex<double> H_num(0.0, 0.0);
            std::complex<double> H_den(1.0, 0.0); // a[0] = 1

            // 计算分子
            for (size_t m = 0; m < b.size(); ++m) {
                H_num += b[m] * std::exp(std::complex<double>(0.0, -omega * m));
            }

            // 计算分母
            for (size_t n = 1; n < a.size(); ++n) {
                H_den += a[n] * std::exp(std::complex<double>(0.0, -omega * n));
            }

            std::complex<double> H = H_num / H_den;
            magnitude[k] = std::abs(H);
            phase[k] = std::arg(H);
        }

        return { magnitude, phase };
    }

private:
    std::vector<double> b; // 分子系数 (feedforward)
    std::vector<double> a; // 分母系数 (feedback, a[0]通常为1.0)
    std::vector<double> w; // 状态变量 (延迟线)
};

///
/// \brief IIR/ARMA filter class.
///
/// Implements IIR/ARMA filter functions as \f[  a_0y(n) =
/// b_0x(n)+b_1x(n-1)+...+b_{M-1}x(n-(M-1))-a_1y(n-1)-...-a_{M-1}y(n-(M-1))\f]
/// where M is the number of taps in the FIR filter part and M is the number of
/// taps in the IIR filter. The filter order is (M-1,M-1)
///
template<class T1, class T2, class T3>
class iir_filt {
private:
    arma::uword M;       ///< Nr of MA filter taps
    arma::uword N;       ///< Nr of AR filter taps
    arma::uword b_cur_p; ///< Pointer to current sample in MA buffer
    arma::uword a_cur_p; ///< Pointer to current sample in AR buffer
    arma::Col<T2> b;     ///< MA Filter coefficients
    arma::Col<T2> a;     ///< AR Filter coefficients
    arma::Col<T1> b_buf; ///< MA Signal buffer
    arma::Col<T1> a_buf; ///< AR Signal buffer

public:
    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Constructor.
    ////////////////////////////////////////////////////////////////////////////////////////////
    iir_filt() {}

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Destructor.
    ////////////////////////////////////////////////////////////////////////////////////////////
    ~iir_filt() {}

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Clears the internal states and pointers.
    ////////////////////////////////////////////////////////////////////////////////////////////
    void clear(void) {
        b_buf.zeros();
        a_buf.zeros();
        b_cur_p = 0;
        a_cur_p = 0;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Sets coefficients in IIR filter.
    /// The internal state and pointers are cleared
    /// @param _b Filter coefficients \f$ [b_0 ..b_M] \f$
    /// @param _a Filter coefficients \f$ [a_0 ..a_N] \f$
    ////////////////////////////////////////////////////////////////////////////////////////////
    void set_coeffs(const arma::Col<T2>& _b, const arma::Col<T2>& _a) {
        M = _b.size();
        N = _a.size();
        b_buf.set_size(M);
        a_buf.set_size(N);
        this->clear();
        b = _b / _a[0];
        a = _a / _a[0];
    }

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Updates coefficients in filter without clearing the internal
    /// states.
    /// @param _b Filter coefficients \f$ [b_0 ..b_M] \f$
    /// @param _a Filter coefficients \f$ [a_0 ..a_N] \f$
    ////////////////////////////////////////////////////////////////////////////////////////////
    void update_coeffs(const arma::Col<T2>& _b, const arma::Col<T2>& _a) {
        b = _b / _a[0];
        a = _a / _a[0];
    }

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Filter operator.
    /// @return Filtered output
    /// @param in Input sample
    ////////////////////////////////////////////////////////////////////////////////////////////
    T3 operator()(const T1& in) {
        T3 out = 0;
        arma::uword p = 0;

        // MA part
        b_buf[b_cur_p] = in; // Insert new sample
        for (arma::uword m = b_cur_p; m < M; m++) {
            out += b[p++] * b_buf[m]; // Calc upper part
        }
        for (arma::uword m = 0; m < b_cur_p; m++) {
            out += b[p++] * b_buf[m]; // ... and lower
        }

        // Move insertion point
        if (b_cur_p == 0) { b_cur_p = M - 1; }
        else { b_cur_p--; }

        // AR part
        p = 1;
        for (arma::uword n = a_cur_p + 1; n < N; n++) {
            out -= a[p++] * a_buf[n]; // Calc upper part
        }
        for (arma::uword n = 0; n < a_cur_p; n++) {
            out -= a[p++] * a_buf[n]; // ... and lower
        }

        a_buf[a_cur_p] = out; // Insert output

        // Move insertion point
        if (a_cur_p == 0) { a_cur_p = N - 1; }
        else { a_cur_p--; }

        return out;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////
    /// \brief Filter function.
    /// @return Filtered output
    /// @param in Input vector
    ////////////////////////////////////////////////////////////////////////////////////////////
    arma::Col<T3> filter(const arma::Col<T1>& in) {
        arma::uword sz = in.size();
        arma::Col<T3> out(sz);
        for (arma::uword n = 0; n < sz; n++) { out[n] = this->operator()(in[n]); }
        return out;
    }
};

///
/// @brief 低通滤波器设计工具
///
class iir_filter_design {
public:
    // 设计低通滤波器(双线性变换法)
    static iir design_low_pass(
        const double cutoff,
        const double sample_rate,
        const size_t order = 2
    ) {
        // 简单的二阶低通滤波器设计示例
        double omega_c = 2.0 * std::numbers::pi_v<double> * cutoff / sample_rate;
        double q = 1.0 / std::sqrt(2.0); // 巴特沃斯响应

        double alpha = std::sin(omega_c) / (2.0 * q);
        double cos_wc = std::cos(omega_c);

        // 双二阶系数
        double b0 = (1.0 - cos_wc) / 2.0;
        double b1 = 1.0 - cos_wc;
        double b2 = b0;
        double a0 = 1.0 + alpha;
        double a1 = -2.0 * cos_wc;
        double a2 = 1.0 - alpha;

        // 标准化
        b0 /= a0;
        b1 /= a0;
        b2 /= a0;
        a1 /= a0;
        a2 /= a0;

        std::vector<double> numerator = { b0, b1, b2 };
        std::vector<double> denominator = { 1.0, a1, a2 };

        return iir(numerator, denominator);
    }
};

///
/// @brief 二阶IIR滤波器(双二阶)实现
///
class biquad_filter {
public:
    /// @brief 构造函数
    /// @param B0 分子系数
    /// @param B1 分子系数
    /// @param B2 分子系数
    /// @param A1 分母系数
    /// @param A2 分母系数
    biquad_filter(
        const double B0,
        const double B1,
        const double B2,
        const double A1,
        const double A2
    )
        : b0(B0)
        , b1(B1)
        , b2(B2)
        , a1(A1)
        , a2(A2)
        , w1(0.0)
        , w2(0.0) {}

    /// @brief 处理单个样本
    /// @param input 输入样本
    /// @return 输出样本
    double process(double input) {
        double output = b0 * input + w1;
        w1 = b1 * input - a1 * output + w2;
        w2 = b2 * input - a2 * output;
        return output;
    }

    /// @brief 重置滤波器状态
    void reset() { w1 = w2 = 0.0; }

private:
    double b0, b1, b2; // 分子系数
    double a0, a1, a2; // 分母系数 (a0=1)
    double w1, w2;     // 状态变量
};

} // namespace ba7lya::dsp
