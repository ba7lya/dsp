// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file poly.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief polynomial function
/// @version 0.1
/// @date 2026-03-26
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/vec.h>

namespace ba7lya::dsp {

/// @brief Create a polynomial of the given roots
/// @details Create a polynomial \c p with roots \c r
/// @param r the roots
/// @param p the polynomial
void make_poly(const vec& r, vec& p);
inline vec make_poly(const vec& r);
void make_poly(const cvec& r, cvec& p);
inline cvec make_poly(const cvec& r);

/// @brief Calculate the roots of the polynomial
/// @details Calculate the roots \c r of the polynomial \c p
/// @param p the polynomial
/// @param r the roots
void roots(const vec& p, cvec& r);
inline cvec roots(const vec& p);
void roots(const cvec& p, cvec& r);
inline cvec roots(const cvec& p);

/// @brief Evaluate polynomial
/// @details Evaluate the polynomial \c p (of length \f$N+1\f$ at the points \c x
///  The output is given by
///  \f[
///  p_0 x^N + p_1 x^{N-1} + \ldots + p_{N-1} x + p_N
///  \f]
/// @param p
/// @param x
/// @return
vec eval_poly(const vec& p, const vec& x);
cvec eval_poly(const vec& p, const cvec& x);
cvec eval_poly(const cvec& p, const vec& x);
cvec eval_poly(const cvec& p, const cvec& x);

/// @brief Chebyshev polynomial of the first kind
/// @details Chebyshev polynomials of the first kind can be defined as follows:
/// \f[
/// T(x) = \left\{
/// \begin{array}{ll}
/// \cos(n\arccos(x)),& |x| \leq 0 \\
/// \cosh(n\mathrm{arccosh}(x)),& x > 1 \\
/// (-1)^n
/// \cosh(n\mathrm{arccosh}(-x)),& x < -1
/// \end{array}
/// \right.
/// \f]
/// @param n order of the Chebyshev polynomial
/// @param x value at which the Chebyshev polynomial is to be evaluated
/// @return
double cheb_poly(int n, double x);

/// @brief Chebyshev polynomial of the first kind
/// @details Chebyshev polynomials of the first kind can be defined as follows:
/// \f[
/// T(x) = \left\{
/// \begin{array}{ll}
/// \cos(n\arccos(x)),& |x| \leq 0 \\
/// \cosh(n\mathrm{arccosh}(x)),& x > 1 \\
/// (-1)^n
/// \cosh(n\mathrm{arccosh}(-x)),& x < -1
/// \end{array}
/// \right.
/// \f]
/// @param n order of the Chebyshev polynomial
/// @param x vector of values at which the Chebyshev polynomial is to be evaluated
/// @return values of the Chebyshev polynomial evaluated for each element of \c x
vec cheb_poly(int n, const vec& x);

/// @brief Chebyshev polynomial of the first kind
/// @details Chebyshev polynomials of the first kind can be defined as follows:
/// \f[
/// T(x) = \left\{
/// \begin{array}{ll}
/// \cos(n\arccos(x)),& |x| \leq 0 \\
/// \cosh(n\mathrm{arccosh}(x)),& x > 1 \\
/// (-1)^n
/// \cosh(n\mathrm{arccosh}(-x)),& x < -1
/// \end{array}
/// \right.
/// \f]
/// @param n order of the Chebyshev polynomial
/// @param x matrix of values at which the Chebyshev polynomial is to be evaluated
/// @return values of the Chebyshev polynomial evaluated for each element in \c x.
mat cheb_poly(int n, const mat& x);

} // namespace ba7lya::dsp
