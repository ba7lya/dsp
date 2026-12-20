// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file ma_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>

namespace ba7lya::dsp {

///
/// \brief Moving Average Filter Base Class.
/// \ingroup filters
///
/// This class implements a moving average (MA) filter according to
/// \f[
/// y(n) = b(0)*x(n) + b(1)*x(n-1) + ... + b(N)*x(n-N)
/// \f]
/// where \a b is the filter coefficients, \a x is the input and \a y is the output.
///
/// When filtering a vector, the length of the output vector equals the length of the input vector.
/// Internal states are kept in a filter memory.
/// The first time the filter is used the internal states have been set to zero.
///
/// The class is templated as follows:
/// <ul>
/// <li> \c T1 is the type of the input samples</li>
/// <li> \c T2 is the type of the filter coefficients</li>
/// <li> \c T3 is the type of the output samples</li>
/// </ul>
///
template<class T1, class T2, class T3>
class ma_filter : public Filter<T1, T2, T3> {
public:
    explicit ma_filter();
    //! Class constructor setting the coefficients in the filter
    explicit ma_filter(const vec<T2>& b);

    virtual ~ma_filter() {}

    //! Filter coefficient access function
    vec<T2> get_coeffs() const { return coeffs; }

    //! Set the filter coefficients
    void set_coeffs(const vec<T2>& b);

    //! Clears the filter memory
    void clear() { mem.clear(); }

    //! Get state of filter
    vec<T3> get_state() const;
    //! Set state of filter
    void set_state(const vec<T3>& state);

private:
    virtual T3 filter(const T1 Sample);

    vec<T3> mem;
    vec<T2> coeffs;
    int inptr;
    bool init;
};

template<class T1, class T2, class T3>
ma_filter<T1, T2, T3>::ma_filter()
    : Filter<T1, T2, T3>() {
    inptr = 0;
    init = false;
}

template<class T1, class T2, class T3>
ma_filter<T1, T2, T3>::ma_filter(const vec<T2>& b)
    : Filter<T1, T2, T3>() {
    set_coeffs(b);
}

template<class T1, class T2, class T3>
void ma_filter<T1, T2, T3>::set_coeffs(const vec<T2>& b) {
    it_assert(b.size() > 0, "ma_filter: size of filter is 0!");

    coeffs = b;
    mem.set_size(coeffs.size(), false);
    mem.clear();
    inptr = 0;
    init = true;
}

template<class T1, class T2, class T3>
vec<T3> ma_filter<T1, T2, T3>::get_state() const {
    it_assert(init == true, "ma_filter: filter coefficients are not set!");

    int offset = inptr;
    vec<T3> state(mem.size());

    for (int n = 0; n < mem.size(); n++) {
        state(n) = mem(offset);
        offset = (offset + 1) % mem.size();
    }

    return state;
}

template<class T1, class T2, class T3>
void ma_filter<T1, T2, T3>::set_state(const vec<T3>& state) {
    it_assert(init == true, "ma_filter: filter coefficients are not set!");
    it_assert(state.size() == mem.size(), "ma_filter: Invalid state vector!");

    mem = state;
    inptr = 0;
}

template<class T1, class T2, class T3>
T3 ma_filter<T1, T2, T3>::filter(const T1 Sample) {
    it_assert(init == true, "ma_filter: Filter coefficients are not set!");
    T3 s = 0;

    mem(inptr) = Sample;
    int L = mem.length() - inptr;

    for (int i = 0; i < L; i++) { s += coeffs(i) * mem(inptr + i); }
    for (int i = 0; i < inptr; i++) { s += coeffs(L + i) * mem(i); }

    inptr--;
    if (inptr < 0) { inptr += mem.length(); }

    return s;
}

template class ma_filter<double, double, double>;
template class ma_filter<double, std::complex<double>, std::complex<double>>;
template class ma_filter<std::complex<double>, double, std::complex<double>>;
template class ma_filter<std::complex<double>, std::complex<double>, std::complex<double>>;

} // namespace ba7lya::dsp
