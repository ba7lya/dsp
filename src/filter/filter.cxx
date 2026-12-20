// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file filter.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#include <cassert>
#include <itpp/base/matfunc.h>
#include <itpp/base/math/trig_hyp.h>
#include <itpp/signal/filter.h>
#include <itpp/signal/window.h>

namespace ba7lya::dsp {

vec filter(const vec& b, const vec& a, const vec& input) {
    ARMA_Filter<double, double, double> f(b, a);
    return f(input);
}

cvec filter(const vec& b, const vec& a, const cvec& input) {
    ARMA_Filter<std::complex<double>, double, std::complex<double>> f(b, a);
    return f(input);
}

cvec filter(const cvec& b, const cvec& a, const cvec& input) {
    ARMA_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(b, a);
    return f(input);
}

cvec filter(const cvec& b, const cvec& a, const vec& input) {
    ARMA_Filter<double, std::complex<double>, std::complex<double>> f(b, a);
    return f(input);
}

vec filter(const vec& b, const int one, const vec& input) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<double, double, double> f(b);
    return f(input);
}

cvec filter(const vec& b, const int one, const cvec& input) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<std::complex<double>, double, std::complex<double>> f(b);
    return f(input);
}

cvec filter(const cvec& b, const int one, const cvec& input) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(b);
    return f(input);
}

cvec filter(const cvec& b, const int one, const vec& input) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<double, std::complex<double>, std::complex<double>> f(b);
    return f(input);
}

vec filter(const int one, const vec& a, const vec& input) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<double, double, double> f(a);
    return f(input);
}

cvec filter(const int one, const vec& a, const cvec& input) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<std::complex<double>, double, std::complex<double>> f(a);
    return f(input);
}

cvec filter(const int one, const cvec& a, const cvec& input) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(a);
    return f(input);
}

cvec filter(const int one, const cvec& a, const vec& input) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<double, std::complex<double>, std::complex<double>> f(a);
    return f(input);
}

vec filter(const vec& b, const vec& a, const vec& input, const vec& state_in, vec& state_out) {
    ARMA_Filter<double, double, double> f(b, a);
    f.set_state(state_in);
    vec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const vec& b, const vec& a, const cvec& input, const cvec& state_in, cvec& state_out) {
    ARMA_Filter<std::complex<double>, double, std::complex<double>> f(b, a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(
    const cvec& b,
    const cvec& a,
    const cvec& input,
    const cvec& state_in,
    cvec& state_out
) {
    ARMA_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(b, a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const cvec& b, const cvec& a, const vec& input, const cvec& state_in, cvec& state_out) {
    ARMA_Filter<double, std::complex<double>, std::complex<double>> f(b, a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

vec filter(const vec& b, const int one, const vec& input, const vec& state_in, vec& state_out) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<double, double, double> f(b);
    f.set_state(state_in);
    vec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const vec& b, const int one, const cvec& input, const cvec& state_in, cvec& state_out) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<std::complex<double>, double, std::complex<double>> f(b);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(
    const cvec& b,
    const int one,
    const cvec& input,
    const cvec& state_in,
    cvec& state_out
) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(b);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const cvec& b, const int one, const vec& input, const cvec& state_in, cvec& state_out) {
    assert(one == 1, "filter(): in a MA filter a=1");
    MA_Filter<double, std::complex<double>, std::complex<double>> f(b);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

vec filter(const int one, const vec& a, const vec& input, const vec& state_in, vec& state_out) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<double, double, double> f(a);
    f.set_state(state_in);
    vec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const int one, const vec& a, const cvec& input, const cvec& state_in, cvec& state_out) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<std::complex<double>, double, std::complex<double>> f(a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(
    const int one,
    const cvec& a,
    const cvec& input,
    const cvec& state_in,
    cvec& state_out
) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<std::complex<double>, std::complex<double>, std::complex<double>> f(a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

cvec filter(const int one, const cvec& a, const vec& input, const cvec& state_in, cvec& state_out) {
    assert(one == 1, "filter(): in a AR filter b=1");
    AR_Filter<double, std::complex<double>, std::complex<double>> f(a);
    f.set_state(state_in);
    cvec output = f(input);
    state_out = f.get_state();
    return output;
}

} // namespace ba7lya::dsp
