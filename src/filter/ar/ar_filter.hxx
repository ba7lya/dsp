// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file ar_filter.hxx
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
/// @brief Autoregressive (AR) Filter Base Class.
///
/// @details This class implements a autoregressive (AR) filter according to
/// \f[
/// a(0)*y(n) = x(n) - a(1)*y(n-1) - ... - a(N)*y(n-N)
/// \f]
/// where a is the filter coefficients, x is the input and y is the output.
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
class ar_filter : public filter<T1, T2, T3> {
public:
    explicit ar_filter()
        : Filter<T1, T2, T3>() {
        inptr = 0;
        init = false;
    }

    /// @brief constructor
    /// @param a the coefficients in the filter
    explicit ar_filter(const vec<T2>& a)
        : Filter<T1, T2, T3>() {
        set_coeffs(a);
    }

    virtual ~ar_filter() {}

    // Set the filter coefficients (and order)
    void set_coeffs(const vec<T2>& a) {
        it_assert(a.size() > 0, "ar_filter: size of filter is 0!");
        it_assert(a(0) != T2(0), "ar_filter: a(0) cannot be 0!");

        a0.set_size(1); // needed to keep the first coefficient for future reuse
        a0(0) = a(0);
        coeffs = a / a0(0);

        mem.set_size(coeffs.size() - 1, false);
        mem.clear();
        inptr = 0;
        init = true;
    }

    // Filter coefficient access function
    vec<T2> get_coeffs() const { return coeffs; }

    // Clears the filter memory
    void clear() { mem.clear(); }

    // Get state of filter
    vec<T3> get_state() const {
        it_assert(init == true, "ar_filter: filter coefficients are not set!");

        int offset = inptr;
        vec<T3> state(mem.size());

        for (int n = 0; n < mem.size(); n++) {
            state(n) = mem(offset);
            offset = (offset + 1) % mem.size();
        }

        return state;
    }

    // Set state of filter
    void set_state(const vec<T3>& state) {
        it_assert(init == true, "ar_filter: filter coefficients are not set!");
        it_assert(state.size() == mem.size(), "ar_filter: Invalid state vector!");

        mem = state;
        inptr = 0;
    }

private:
    virtual T3 filter(const T1 Sample) {
        it_assert(init == true, "ar_filter: Filter coefficients are not set!");
        T3 s = Sample;

        if (mem.size() == 0) { return (s / a0(0)); }

        int L = mem.size() - inptr;
        for (int i = 0; i < L; i++) {
            s -= mem(i + inptr) * coeffs(i + 1); // All coeffs except a(0)
        }
        for (int i = 0; i < inptr; i++) {
            s -= mem(i) * coeffs(L + i + 1); // All coeffs except a(0)
        }

        inptr--;
        if (inptr < 0) { inptr += mem.size(); }
        mem(inptr) = s;

        return (s / a0(0));
    }

    vec<T3> mem;
    vec<T2> coeffs;
    vec<T2> a0;
    int inptr;
    bool init;
};

template class ar_filter<double, double, double>;
template class ar_filter<double, std::complex<double>, std::complex<double>>;
template class ar_filter<std::complex<double>, double, std::complex<double>>;
template class ar_filter<std::complex<double>, std::complex<double>, std::complex<double>>;

} // namespace ba7lya::dsp
