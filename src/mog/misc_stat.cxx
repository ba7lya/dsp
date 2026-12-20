// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file misc_stat.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#include <itpp/base/algebra/svd.h>
#include <itpp/stat/misc_stat.h>

namespace ba7lya::dsp {

double mean(const vec& v) { return sum(v) / v.length(); }

std::complex<double> mean(const cvec& v) { return sum(v) / double(v.size()); }

double mean(const svec& v) { return (double)sum(v) / v.length(); }

double mean(const ivec& v) { return (double)sum(v) / v.length(); }

double mean(const mat& m) { return sum(sum(m)) / (m.rows() * m.cols()); }

std::complex<double> mean(const cmat& m) {
    return sum(sum(m)) / static_cast<std::complex<double>>(m.rows() * m.cols());
}

double mean(const smat& m) { return static_cast<double>(sum(sum(m))) / (m.rows() * m.cols()); }

double mean(const imat& m) { return static_cast<double>(sum(sum(m))) / (m.rows() * m.cols()); }

double norm(const cvec& v) {
    double E = 0.0;
    for (int i = 0; i < v.length(); i++) { E += std::norm(v[i]); }

    return std::sqrt(E);
}

double norm(const cvec& v, int p) {
    double E = 0.0;
    for (int i = 0; i < v.size(); i++) {
        E += std::pow(std::norm(v[i]), p / 2.0); // Yes, 2.0 is correct!
    }

    return std::pow(E, 1.0 / p);
}

double norm(const cvec& v, const std::string&) { return norm(v, 2); }

///
/// Calculate the p-norm of a real matrix
/// p = 1: max(svd(m))
/// p = 2: max(sum(abs(X)))
///
double norm(const mat& m, int p) {
    it_assert((p == 1) || (p == 2), "norm(): Can only calculate a matrix norm of order 1 or 2");

    if (p == 1) { return max(sum(abs(m))); }
    else { return max(svd(m)); }
}

///
/// Calculate the p-norm of a complex matrix
/// p = 1: max(svd(m))
/// p = 2: max(sum(abs(X)))
///
double norm(const cmat& m, int p) {
    it_assert((p == 1) || (p == 2), "norm(): Can only calculate a matrix norm of order 1 or 2");

    if (p == 1) { return max(sum(abs(m))); }
    else { return max(svd(m)); }
}

// Calculate the Frobenius norm of matrix m for s = "fro"
double norm(const mat& m, const std::string& s) {
    it_assert(s == "fro", "norm(): Unrecognised norm");
    double E = 0.0;
    for (int r = 0; r < m.rows(); ++r) {
        for (int c = 0; c < m.cols(); ++c) { E += m(r, c) * m(r, c); }
    }
    return std::sqrt(E);
}

// Calculate the Frobenius norm of matrix m for s = "fro"
double norm(const cmat& m, const std::string& s) {
    it_assert(s == "fro", "norm(): Unrecognised norm");
    double E = 0.0;
    for (int r = 0; r < m.rows(); ++r) {
        for (int c = 0; c < m.cols(); ++c) { E += std::norm(m(r, c)); }
    }
    return std::sqrt(E);
}

double variance(const cvec& v) {
    int len = v.size();
    double sq_sum = 0.0;
    std::complex<double> sum = 0.0;
    const std::complex<double>* p = v._data();

    for (int i = 0; i < len; i++, p++) {
        sum += *p;
        sq_sum += std::norm(*p);
    }

    return (double)(sq_sum - std::norm(sum) / len) / (len - 1);
}

double moment(const vec& x, const int r) {
    double m = mean(x), mr = 0;
    int n = x.size();
    double temp;

    switch (r) {
    case 1:
        for (int j = 0; j < n; j++) { mr += (x(j) - m); }
        break;
    case 2:
        for (int j = 0; j < n; j++) { mr += (x(j) - m) * (x(j) - m); }
        break;
    case 3:
        for (int j = 0; j < n; j++) { mr += (x(j) - m) * (x(j) - m) * (x(j) - m); }
        break;
    case 4:
        for (int j = 0; j < n; j++) {
            temp = (x(j) - m) * (x(j) - m);
            temp *= temp;
            mr += temp;
        }
        break;
    default:
        for (int j = 0; j < n; j++) { mr += std::pow(x(j) - m, double(r)); }
        break;
    }

    return mr / n;
}

double skewness(const vec& x) {
    int n = x.size();

    double k2 = variance(x) * n / (n - 1);                // 2nd k-statistic
    double k3 = moment(x, 3) * n * n / (n - 1) / (n - 2); // 3rd k-statistic

    return k3 / std::pow(k2, 3.0 / 2.0);
}

double kurtosisexcess(const vec& x) {
    int n = x.size();
    double m2 = variance(x);
    double m4 = moment(x, 4);

    // 2nd k-statistic
    double k2 = m2 * n / (n - 1);
    // 4th k-statistic
    double k4 = (m4 * (n + 1) - 3 * (n - 1) * m2 * m2) * n * n / (n - 1) / (n - 2) / (n - 3);

    return k4 / (k2 * k2);
}

} // namespace ba7lya::dsp
