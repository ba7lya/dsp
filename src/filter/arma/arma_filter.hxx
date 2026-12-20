// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file arma_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>

#include "filter.hxx"

namespace ba7lya::dsp {

///
/// @brief Autoregressive Moving Average (ARMA) Filter Base Class.
///
/// @details This class implements a autoregressive moving average (ARMA) filter according to
/// \f[
/// a(0)*y(n) = b(0)*x(n) + b(1)*x(n-1) + \ldots + b(N_b)*x(n-N_b)
///          - a(1)*y(n-1) - \ldots - a(N_a)*y(n-N_a)
/// \f]
///
/// where a and b are the filter coefficients, x is the input and y is the output.
///
/// When filtering a vector, the length of the output vector equals the length of the input vector.
/// Internal states are kept in a filter memory.
/// The first time the filter is used the internal states have been set to zero.
///
/// The class is templated as follows:
/// <ul>
/// <li> T1 is the type of the input samples</li>
/// <li> T2 is the type of the filter coefficients</li>
/// <li> T3 is the type of the output samples</li>
/// </ul>
///
template<class T1, class T2, class T3>
class arma_filter : public Filter<T1, T2, T3> {
public:
    explicit arma_filter();

    // Class constructor setting the coefficients in the filter
    explicit arma_filter(const vec<T2>& b, const vec<T2>& a);

    virtual ~arma_filter() {}

    // Filter a coefficient access function
    vec<T2> get_coeffs_a() const { return acoeffs; }

    // Filter b coefficient access function
    vec<T2> get_coeffs_b() const { return bcoeffs; }

    // Filter coefficient access function
    void get_coeffs(vec<T2>& b, vec<T2>& a) const {
        b = bcoeffs;
        a = acoeffs;
    }

    // Set the filter coefficients (and order)
    void set_coeffs(const vec<T2>& b, const vec<T2>& a);

    // Clears the filter memory
    void clear() { mem.clear(); }

    // Get state of filter
    vec<T3> get_state() const;

    // Set state of filter
    void set_state(const vec<T3>& state);

private:
    virtual T3 filter(const T1 Sample);

    vec<T3> mem;
    vec<T2> acoeffs, bcoeffs;
    int inptr;
    bool init;
};

template<class T1, class T2, class T3>
arma_filter<T1, T2, T3>::arma_filter()
    : Filter<T1, T2, T3>() {
    inptr = 0;
    init = false;
}

template<class T1, class T2, class T3>
arma_filter<T1, T2, T3>::arma_filter(const vec<T2>& b, const vec<T2>& a)
    : Filter<T1, T2, T3>() {
    set_coeffs(b, a);
}

template<class T1, class T2, class T3>
void arma_filter<T1, T2, T3>::set_coeffs(const vec<T2>& b, const vec<T2>& a) {
    it_assert(a.size() > 0 && b.size() > 0, "arma_filter: size of filter is 0!");
    it_assert(a(0) != T2(0), "arma_filter: a(0) cannot be 0!");

    acoeffs = a / a(0);
    bcoeffs = b / a(0);

    mem.set_size(std::max(a.size(), b.size()) - 1, false);
    mem.clear();
    inptr = 0;
    init = true;
}

template<class T1, class T2, class T3>
vec<T3> arma_filter<T1, T2, T3>::get_state() const {
    it_assert(init == true, "arma_filter: filter coefficients are not set!");

    int offset = inptr;
    vec<T3> state(mem.size());

    for (int n = 0; n < mem.size(); n++) {
        state(n) = mem(offset);
        offset = (offset + 1) % mem.size();
    }

    return state;
}

template<class T1, class T2, class T3>
void arma_filter<T1, T2, T3>::set_state(const vec<T3>& state) {
    it_assert(init == true, "arma_filter: filter coefficients are not set!");
    it_assert(state.size() == mem.size(), "arma_filter: Invalid state vector!");

    mem = state;
    inptr = 0;
}

template<class T1, class T2, class T3>
T3 arma_filter<T1, T2, T3>::filter(const T1 Sample) {
    it_assert(init == true, "arma_filter: Filter coefficients are not set!");
    T3 z = Sample;
    T3 s;

    for (int i = 0; i < acoeffs.size() - 1; i++) { // All AR-coeff except a(0).
        z -= mem((i + inptr) % mem.size()) * acoeffs(i + 1);
    }
    s = z * bcoeffs(0);

    for (int i = 0; i < bcoeffs.size() - 1; i++) { // All MA-coeff except b(0).
        s += mem((i + inptr) % mem.size()) * bcoeffs(i + 1);
    }

    inptr--;
    if (inptr < 0) { inptr += mem.size(); }
    mem(inptr) = z;

    mem(inptr) = z; // Store in the internal state.

    return s;
}

template class arma_filter<double, double, double>;
template class arma_filter<double, std::complex<double>, std::complex<double>>;
template class arma_filter<std::complex<double>, double, std::complex<double>>;
template class arma_filter<std::complex<double>, std::complex<double>, std::complex<double>>;

///
/// \brief ARMA filter function
/// \ingroup filters
///
/// These functions implements a autoregressive moving average (ARMA) filter according to
/// \f[
/// a(0)*y(n) = b(0)*x(n) + b(1)*x(n-1) + \ldots + b(N_b)*x(n-N_b)
///   - a(1)*y(n-1) - \ldots - a(N_a)*y(n-N_a)
/// \f]
///
/// where a and b are the filter coefficients, x is the input and y is the output.
///
/// Setting a=1 gives a MA filter and b=1 gives a AR filter.
/// The length of the output vector equals the length of the input vector.
/// The state vectors state_in and state_out is of length \f$max(N_a, n_b) - 1\f$.
///
/// If no start state state_in is given it is set to zero.
///
vec filter(const vec& b, const vec& a, const vec& input);
cvec filter(const vec& b, const vec& a, const cvec& input);
cvec filter(const cvec& b, const cvec& a, const cvec& input);
cvec filter(const cvec& b, const cvec& a, const vec& input);

vec filter(const vec& b, const int one, const vec& input);
cvec filter(const vec& b, const int one, const cvec& input);
cvec filter(const cvec& b, const int one, const cvec& input);
cvec filter(const cvec& b, const int one, const vec& input);

vec filter(const int one, const vec& a, const vec& input);
cvec filter(const int one, const vec& a, const cvec& input);
cvec filter(const int one, const cvec& a, const cvec& input);
cvec filter(const int one, const cvec& a, const vec& input);

vec filter(const vec& b, const vec& a, const vec& input, const vec& state_in, vec& state_out);
cvec filter(const vec& b, const vec& a, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const cvec& b, const cvec& a, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const cvec& b, const cvec& a, const vec& input, const cvec& state_in, cvec& state_out);

vec filter(const vec& b, const int one, const vec& input, const vec& state_in, vec& state_out);
cvec filter(const vec& b, const int one, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const cvec& b, const int one, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const cvec& b, const int one, const vec& input, const cvec& state_in, cvec& state_out);

vec filter(const int one, const vec& a, const vec& input, const vec& state_in, vec& state_out);
cvec filter(const int one, const vec& a, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const int one, const cvec& a, const cvec& input, const cvec& state_in, cvec& state_out);
cvec filter(const int one, const cvec& a, const vec& input, const cvec& state_in, cvec& state_out);

} // namespace ba7lya::dsp
