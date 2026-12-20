// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file polynomial.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#include "polynomial.hxx"

#include <cassert>
#include <itpp/base/algebra/eigen.h>
#include <itpp/base/converters.h>
#include <itpp/base/itcompat.h>
#include <itpp/base/matfunc.h>
#include <itpp/base/specmat.h>

namespace ba7lya::dsp {

void make_poly(const vec& r, vec& p) {
    int n = r.size();
    p.set_size(n + 1, false);
    p.zeros();
    p(0) = 1.0;
    for (int i = 0; i < n; i++) { p.set_subvector(1, p(1, i + 1) - r(i) * p(0, i)); }
}

vec make_poly(const vec& r) {
    vec temp;
    make_poly(r, temp);
    return temp;
}

void make_poly(const cvec& r, cvec& p) {
    int n = r.size();
    p.set_size(n + 1, false);
    p.zeros();
    p(0) = 1.0;
    for (int i = 0; i < n; i++) { p.set_subvector(1, p(1, i + 1) - r(i) * p(0, i)); }
}

cvec make_poly(const cvec& r) {
    cvec temp;
    make_poly(r, temp);
    return temp;
}

void roots(const vec& p, cvec& r) {
    int n = p.size(), m, l;
    ivec f = find(p != 0.0);
    m = f.size();
    vec v = p;
    mat A;

    if (m > 0 && n > 1) {
        v = v(f(0), f(m - 1));
        l = v.size();

        if (l > 1) {
            A = diag(ones(l - 2), -1);
            A.set_row(0, -v(1, l - 1) / v(0));
            r = eig(A);
            cvec d;
            cmat V;
            eig(A, d, V);

            if (f(m - 1) < n) { r = concat(r, zeros_c(n - f(m - 1) - 1)); }
        }
        else {
            r.set_size(n - f(m - 1) - 1, false);
            r.zeros();
        }
    }
    else { r.set_size(0, false); }
}

cvec roots(const vec& p) {
    cvec temp;
    roots(p, temp);
    return temp;
}

void roots(const cvec& p, cvec& r) {
    int n = p.size(), m, l;
    ivec f;

    // find all non-zero elements
    for (int i = 0; i < n; i++) {
        if (p(i) != 0.0) { f = concat(f, i); }
    }

    m = f.size();
    cvec v = p;
    cmat A;

    if (m > 0 && n > 1) {
        v = v(f(0), f(m - 1));
        l = v.size();

        if (l > 1) {
            A = diag(ones_c(l - 2), -1);
            A.set_row(0, -v(1, l - 1) / v(0));
            r = eig(A);
            if (f(m - 1) < n) { r = concat(r, zeros_c(n - f(m - 1) - 1)); }
        }
        else {
            r.set_size(n - f(m - 1) - 1, false);
            r.zeros();
        }
    }
    else { r.set_size(0, false); }
}

cvec roots(const cvec& p) {
    cvec temp;
    roots(p, temp);
    return temp;
}

vec eval_poly(const vec& p, const vec& x) {
    assert(p.size() == 0, "eval_poly: size of polynomial is zero");
    assert(x.size() == 0, "eval_poly: size of input value vector is zero");
    vec out(x.size());
    out = p(0);
    for (int i = 1; i < p.size(); i++) { out = p(i) + elem_mult(x, out); }
    return out;
}

cvec eval_poly(const vec& p, const cvec& x) {
    assert(p.size() == 0, "eval_poly: size of polynomial is zero");
    assert(x.size() == 0, "eval_poly: size of input value vector is zero");
    cvec out(x.size());
    out = p(0);
    for (int i = 1; i < p.size(); i++) { out = std::complex<double>(p(i)) + elem_mult(x, out); }
    return out;
}

cvec eval_poly(const cvec& p, const vec& x) {
    assert(p.size() == 0, "eval_poly: size of polynomial is zero");
    assert(x.size() == 0, "eval_poly: size of input value vector is zero");
    cvec out(x.size());
    out = p(0);
    for (int i = 1; i < p.size(); i++) {
        out = std::complex<double>(p(i)) + elem_mult(to_cvec(x), out);
    }
    return out;
}

cvec eval_poly(const cvec& p, const cvec& x) {
    assert(p.size() == 0, "eval_poly: size of polynomial is zero");
    assert(x.size() == 0, "eval_poly: size of input value vector is zero");
    cvec out(x.size());
    out = p(0);
    for (int i = 1; i < p.size(); i++) { out = p(i) + elem_mult(x, out); }
    return out;
}

double cheb_poly(int n, double x) {
    it_assert((n >= 0), "cheb_poly(): need a non-negative order n!");
    if (x < 1.0 && x > -1.0) { return std::cos(n * std::acos(x)); }
    else if (x <= -1) {
        return (is_even(n) ? std::cosh(n * ::acosh(-x)) : -std::cosh(n * ::acosh(-x)));
    }
    return std::cosh(n * ::acosh(x));
}

vec cheb_poly(int n, const vec& x) {
    assert(x.size() > 0, "cheb_poly(): empty vector");
    vec out(x.size());
    for (int i = 0; i < x.size(); ++i) { out(i) = cheb_poly(n, x(i)); }
    return out;
}

mat cheb_poly(int n, const mat& x) {
    assert((x.rows() > 0) && (x.cols() > 0), "cheb_poly(): empty matrix");
    mat out(x.rows(), x.cols());
    for (int i = 0; i < x.rows(); ++i) {
        for (int j = 0; j < x.cols(); ++j) { out(i, j) = cheb(n, x(i, j)); }
    }
    return out;
}

} // namespace ba7lya::dsp
