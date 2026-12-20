// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Definitions of Galois Field algebra classes and functions
 * \author Tony Ottosson
 *
 * -------------------------------------------------------------------------
 *
 * Copyright (C) 1995-2010  (see AUTHORS file for a list of contributors)
 *
 * This file is part of IT++ - a C++ library of mathematical, signal
 * processing, speech processing, and communications classes and functions.
 *
 * IT++ is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any
 * later version.
 *
 * IT++ is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along
 * with IT++.  If not, see <http://www.gnu.org/licenses/>.
 *
 * -------------------------------------------------------------------------
 */

#ifndef GALOIS_H
#define GALOIS_H

#include <itpp/base/array.h>
#include <itpp/base/base_exports.h>
#include <itpp/base/binary.h>
#include <itpp/base/converters.h>
#include <itpp/base/vec.h>
#include <itpp/itexports.h>

namespace ba7lya::dsp {

/*!
  \brief Galois Field GF(q).
  \author Tony Ottosson

  Galois field GF(q), where \a q = 2^m. Possible \a m values is \a m = 1,2,...,16.
  Elements are given as exponents of the primitive element \a alpha.
  Observe that the zeroth element are given as "-1". ( log(0)=-Inf ).
  <h3> The following primitve polynomials are used to construct the fields:</h3>
  <ul>
  <li> GF(4): 1+x+x^2 </li>
  <li> GF(8): 1+x+x^3 </li>
  <li> GF(16): 1+x+x^4 </li>
  <li> GF(32): 1+x^2+x^5 </li>
  <li> GF(64): 1+x^2+x^6 </li>
  <li> GF(128): 1+x^3+x^7 </li>
  <li> GF(256): 1+x^2+x^3+x^4+x^8 </li>
  <li> GF(512): 1+x^4+x^9 </li>
  <li> GF(1024): 1+x^3+x^10 </li>
  <li> GF(2^11): 1+x^2+x^11 </li>
  <li> GF(2^12): 1+x+x^4+x^12 </li>
  <li> GF(2^13): 1+x+x^3+x^4+x^13 </li>
  <li> GF(2^14): 1+x+x^3+x^5+x^14 </li>
  <li> GF(2^15): 1+x+x^15 </li>
  <li> GF(2^16): 1+x+x^3+x^12+x^16 </li>
  </ul>

  As indicated it is possible to use this class for binary elements, that is GF(2).
  However, this is less efficient
  in storage (each element take 5 bytes of memory) and in speed.
  If possible use the class BIN instead.
  Observe, also that the element "0" is called "-1" and "1" called "0".
*/
class ITPP_EXPORT gf {
public:
    //! Constructor
    gf() { m = 0; }

    //! Constructor
    gf(int qvalue) {
        m = 0;
        if (qvalue == 0) { // qvalue==0 gives the zeroth element
            value = -1;
        }
        else { set_size(qvalue); }
    }

    //! Constructor
    gf(int qvalue, int inexp) {
        m = 0;
        set(qvalue, inexp);
    }

    //! Copy constructor
    gf(const gf& ingf) {
        m = ingf.m;
        value = ingf.value;
    }

    //! GF(q) equals \a alpha ^ \a inexp
    void set(int qvalue, int inexp) {
        set_size(qvalue);
        it_assert_debug(inexp >= -1 && inexp < qvalue - 1, "GF::set, out of range");
        value = inexp;
    }

    /*!
      \brief GF(q) equals the element that corresponds to the given vector space.

      The format is (...,c,b,a), where the element x is given as x=...+c*alpha^2+b*alpha+a.
    */
    void set(int qvalue, const bvec& vectorspace);
    //! set q=2^mvalue
    void set_size(int qvalue);

    //! Return q.
    int get_size() const { return ((m != 0) ? q[m] : 0); }

    /*!
      \brief Returns the vector space representation of GF(q).

      The format is (...,c,b,a), where the element x is given as x=...+c*alpha^2+b*alpha+a.
    */
    bvec get_vectorspace() const;
    //! Returns the alpha exponent
    int get_value() const;
    //! Equality check
    int operator==(const gf& ingf) const;
    //! Not-equality check
    int operator!=(const gf& ingf) const;

    //! GF(q) equals ingf
    void operator=(const gf& ingf);
    //! GF(q) equals alpha^inexp
    void operator=(const int inexp);
    //! sum of two GF(q)
    void operator+=(const gf& ingf);
    //! sum of two GF(q)
    gf operator+(const gf& ingf) const;
    //! Difference of two GF(q), same as sum for q=2^m.
    void operator-=(const gf& ingf);
    //! Difference of two GF(q), same as sum for q=2^m.
    gf operator-(const gf& ingf) const;
    //! product of two GF(q)
    void operator*=(const gf& ingf);
    //! product of two GF(q)
    gf operator*(const gf& ingf) const;
    //! division of two GF(q)
    void operator/=(const gf& ingf);
    //! product of two GF(q)
    gf operator/(const gf& ingf) const;
    //! Output stream for GF(q)
    ITPP_EXPORT friend std::ostream& operator<<(std::ostream& os, const gf& ingf);
    //! Input stream for GF(q)
    ITPP_EXPORT friend std::istream& operator>>(std::istream& is, gf& ingf);

protected:

private:
    char m;
    int value;
    static array<array<int>> alphapow;
    static array<array<int>> logalpha;
    static ivec q;
};

//! \cond

#if (defined(_MSC_VER) && defined(ITPP_SHARED_LIB))
// MSVC explicitely instantiate required template while building the shared library
template class ITPP_EXPORT array<gf>;
#endif

//! \endcond

class gfx;

//! Multiplication of GF and GFX
ITPP_EXPORT gfx operator*(const gf& ingf, const gfx& ingfx);
//! Multiplication of GFX and GF
ITPP_EXPORT gfx operator*(const gfx& ingfx, const gf& ingf);
//! Division of GFX by GF
ITPP_EXPORT gfx operator/(const gfx& ingfx, const gf& ingf);
//! Output stream
ITPP_EXPORT std::ostream& operator<<(std::ostream& os, const gfx& ingfx);

/*!
  \brief Polynomials over GF(q)[x], where q=2^m, m=1,...,16
*/
class ITPP_EXPORT gfx {
public:
    //! Constructor
    gfx();
    //! Constructor
    gfx(int qvalue);
    //! Constructor
    gfx(int qvalue, int indegree);
    //! Constructor
    gfx(int qvalue, const ivec& invalues);
    //! Constructor
    gfx(int qvalue, char* invalues);
    //! Constructor
    gfx(int qvalue, std::string invalues);
    //! Copy constructor
    gfx(const gfx& ingfx);
    //! Return q.
    int get_size() const;
    //! Return degree of GF(q)[x]
    int get_degree() const;
    /*!
      \brief Resize the polynomial to the given \c indegree. If \c copy is set to true, the old
      polynomial's coefficients are kept in the new polynomial, otherwise they are set to zero.
    */
    void set_degree(int indegree, bool copy = false);
    //! Return true degree of GF(q)[x]
    int get_true_degree() const;
    //! Set the GF(q)[x] polynomial
    void set(int qvalue, const char* invalues);
    //! Set the GF(q)[x] polynomial
    void set(int qvalue, const std::string invalues);
    //! Set the GF(q)[x] polynomial
    void set(int qvalue, const ivec& invalues);
    //! Set all coefficients to zero.
    void clear();

    //! Acces to individual element in the GF(q)[x] polynomial
    gf operator[](int index) const {
        it_assert_debug(index <= degree, "GFX::op[], out of range");
        return coeffs(index);
    }

    //! Acces to individual element in the GF(q)[x] polynomial
    gf& operator[](int index) {
        it_assert_debug(index <= degree, "GFX::op[], out of range");
        return coeffs(index);
    }

    //! Copy
    void operator=(const gfx& ingfx);
    //! sum of two GF(q)[x]
    void operator+=(const gfx& ingfx);
    //! sum of two GF(q)[x]
    gfx operator+(const gfx& ingfx) const;
    //! Difference of two GF(q), same as sum for q=2^m.
    void operator-=(const gfx& ingfx);
    //! Difference of two GF(q), same as sum for q=2^m.
    gfx operator-(const gfx& ingfx) const;
    //! product of two GF(q)[x]
    void operator*=(const gfx& ingfx);
    //! product of two GF(q)[x]
    gfx operator*(const gfx& ingfx) const;
    //! Evaluate polynom at alpha^inexp
    gf operator()(const gf& ingf);
    //! Multiply a GF element with a GF(q)[x]
    ITPP_EXPORT friend gfx operator*(const gf& ingf, const gfx& ingfx);
    //! Multiply a GF(q)[x] with a GF element
    ITPP_EXPORT friend gfx operator*(const gfx& ingfx, const gf& ingf);
    //! Divide a GF(q)[x] with a GF element
    ITPP_EXPORT friend gfx operator/(const gfx& ingfx, const gf& ingf);
    //! Output stream
    ITPP_EXPORT friend std::ostream& operator<<(std::ostream& os, const gfx& ingfx);

protected:

private:
    int degree, q;
    array<gf> coeffs;
};

//-------------- Help Functions ------------------
/*!
  \relates GFX
  \brief Int division of GF[q](x) polynomials: m(x) = c(x)/g(x).

  The reminder r(x) is not returned by this function.
*/
ITPP_EXPORT gfx divgfx(const gfx& c, const gfx& g);

/*!
  \relates GFX
  \brief Function that performs int division of gf[q](x) polynomials (a(x)/g(x)) and returns the
  reminder.
*/
ITPP_EXPORT gfx modgfx(const gfx& a, const gfx& b);

// --------------- Inlines ------------------------
// --------------- class GF -----------------------

inline void gf::set(int qvalue, const bvec& vectorspace) {
    set_size(qvalue);
    it_assert_debug(vectorspace.length() == m, "GF::set, out of range");
    value = logalpha(m)(bin2dec(vectorspace));
}

inline bvec gf::get_vectorspace() const {
    bvec temp(m);
    if (value == -1) { temp = dec2bin(m, 0); }
    else { temp = dec2bin(m, alphapow(m)(value)); }
    return temp;
}

inline int gf::get_value() const { return value; }

inline int gf::operator==(const gf& ingf) const {
    if (value == -1 && ingf.value == -1) { return true; }
    if (m == ingf.m && value == ingf.value) { return true; }
    else { return false; }
}

inline int gf::operator!=(const gf& ingf) const {
    gf tmp(*this);
    return !(tmp == ingf);
}

inline void gf::operator=(const gf& ingf) {
    m = ingf.m;
    value = ingf.value;
}

inline void gf::operator=(const int inexp) {
    it_assert_debug(m > 0 && inexp >= -1 && inexp < (q[m] - 1), "GF::op=, out of range");
    value = inexp;
}

inline void gf::operator+=(const gf& ingf) {
    if (value == -1) {
        value = ingf.value;
        m = ingf.m;
    }
    else if (ingf.value != -1) {
        it_assert_debug(ingf.m == m, "GF::op+=, not same field");
        value = logalpha(m)(alphapow(m)(value) ^ alphapow(m)(ingf.value));
    }
}

inline gf gf::operator+(const gf& ingf) const {
    gf tmp(*this);
    tmp += ingf;
    return tmp;
}

inline void gf::operator-=(const gf& ingf) { (*this) += ingf; }

inline gf gf::operator-(const gf& ingf) const {
    gf tmp(*this);
    tmp -= ingf;
    return tmp;
}

inline void gf::operator*=(const gf& ingf) {
    if (value == -1 || ingf.value == -1) { value = -1; }
    else {
        it_assert_debug(ingf.m == m, "GF::op+=, not same field");
        value = (value + ingf.value) % (q[m] - 1);
    }
}

inline gf gf::operator*(const gf& ingf) const {
    gf tmp(*this);
    tmp *= ingf;
    return tmp;
}

inline void gf::operator/=(const gf& ingf) {
    it_assert(
        ingf.value != -1,
        "GF::operator/: division by zero element"
    ); // no division by the zeroth element
    if (value == -1) { value = -1; }
    else {
        it_assert_debug(ingf.m == m, "GF::op+=, not same field");
        value = (value - ingf.value + q[m] - 1) % (q[m] - 1);
    }
}

inline gf gf::operator/(const gf& ingf) const {
    gf tmp(*this);
    tmp /= ingf;
    return tmp;
}

// ------------------ class GFX --------------------
inline gfx::gfx() {
    degree = -1;
    q = 0;
}

inline gfx::gfx(int qvalue) {
    it_assert_debug(qvalue >= 0, "GFX::GFX, out of range");
    q = qvalue;
}

inline void gfx::set(int qvalue, const ivec& invalues) {
    it_assert_debug(qvalue > 0, "GFX::set, out of range");
    degree = invalues.size() - 1;
    coeffs.set_size(degree + 1, false);
    for (int i = 0; i < degree + 1; i++) { coeffs(i).set(qvalue, invalues(i)); }
    q = qvalue;
}

inline void gfx::set(int qvalue, const char* invalues) { set(qvalue, ivec(invalues)); }

inline void gfx::set(int qvalue, const std::string invalues) { set(qvalue, invalues.c_str()); }

inline gfx::gfx(int qvalue, int indegree) {
    it_assert_debug(qvalue > 0 && indegree >= 0, "GFX::GFX, out of range");
    q = qvalue;
    coeffs.set_size(indegree + 1, false);
    degree = indegree;
    for (int i = 0; i < degree + 1; i++) { coeffs(i).set(q, -1); }
}

inline gfx::gfx(int qvalue, const ivec& invalues) { set(qvalue, invalues); }

inline gfx::gfx(int qvalue, char* invalues) { set(qvalue, invalues); }

inline gfx::gfx(int qvalue, std::string invalues) { set(qvalue, invalues.c_str()); }

inline gfx::gfx(const gfx& ingfx) {
    degree = ingfx.degree;
    coeffs = ingfx.coeffs;
    q = ingfx.q;
}

inline int gfx::get_size() const { return q; }

inline int gfx::get_degree() const { return degree; }

inline void gfx::set_degree(int indegree, bool copy) {
    it_assert_debug(indegree >= -1, "GFX::set_degree, out of range");
    coeffs.set_size(indegree + 1, copy);
    degree = indegree;
}

inline int gfx::get_true_degree() const {
    int i = degree;
    while (coeffs(i).get_value() == -1) {
        i--;
        if (i == -1) { break; }
    }
    return i;
}

inline void gfx::clear() {
    it_assert_debug(degree >= 0 && q > 0, "GFX::clear, not set");
    for (int i = 0; i < degree + 1; i++) { coeffs(i).set(q, -1); }
}

inline void gfx::operator=(const gfx& ingfx) {
    degree = ingfx.degree;
    coeffs = ingfx.coeffs;
    q = ingfx.q;
}

inline void gfx::operator+=(const gfx& ingfx) {
    it_assert_debug(q == ingfx.q, "GFX::op+=, not same field");
    if (ingfx.degree > degree) {
        coeffs.set_size(ingfx.degree + 1, true);
        // set new coefficients to the zeroth element
        for (int j = degree + 1; j < coeffs.size(); j++) { coeffs(j).set(q, -1); }
        degree = ingfx.degree;
    }
    for (int i = 0; i < ingfx.degree + 1; i++) { coeffs(i) += ingfx.coeffs(i); }
}

inline gfx gfx::operator+(const gfx& ingfx) const {
    gfx tmp(*this);
    tmp += ingfx;
    return tmp;
}

inline void gfx::operator-=(const gfx& ingfx) { (*this) += ingfx; }

inline gfx gfx::operator-(const gfx& ingfx) const {
    gfx tmp(*this);
    tmp -= ingfx;
    return tmp;
}

inline void gfx::operator*=(const gfx& ingfx) {
    it_assert_debug(q == ingfx.q, "GFX::op*=, Not same field");
    int i, j;
    array<gf> tempcoeffs = coeffs;
    coeffs.set_size(degree + ingfx.degree + 1, false);
    for (j = 0; j < coeffs.size(); j++) {
        coeffs(j).set(q, -1); // set coefficients to the zeroth element (log(0)=-Inf=-1)
    }
    for (i = 0; i < degree + 1; i++) {
        for (j = 0; j < ingfx.degree + 1; j++) { coeffs(i + j) += tempcoeffs(i) * ingfx.coeffs(j); }
    }
    degree = coeffs.size() - 1;
}

inline gfx gfx::operator*(const gfx& ingfx) const {
    gfx tmp(*this);
    tmp *= ingfx;
    return tmp;
}

inline gfx operator*(const gf& ingf, const gfx& ingfx) {
    it_assert_debug(ingf.get_size() == ingfx.q, "GFX::op*, Not same field");
    gfx temp(ingfx);
    for (int i = 0; i < ingfx.degree + 1; i++) { temp.coeffs(i) *= ingf; }
    return temp;
}

inline gfx operator*(const gfx& ingfx, const gf& ingf) { return ingf * ingfx; }

inline gfx operator/(const gfx& ingfx, const gf& ingf) {
    it_assert_debug(ingf.get_size() == ingfx.q, "GFX::op/, Not same field");
    gfx temp(ingfx);
    for (int i = 0; i < ingfx.degree + 1; i++) { temp.coeffs(i) /= ingf; }
    return temp;
}

inline gf gfx::operator()(const gf& ingf) {
    it_assert_debug(q == ingf.get_size(), "GFX::op(), Not same field");
    gf temp(coeffs(0)), ingfpower(ingf);
    for (int i = 1; i < degree + 1; i++) {
        temp += coeffs(i) * ingfpower;
        ingfpower *= ingf;
    }
    return temp;
}

} // namespace ba7lya::dsp

#endif // #ifndef GALOIS_H
