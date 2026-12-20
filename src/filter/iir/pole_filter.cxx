// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file pole_filter.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "pole_filter.hxx"

#include "common.hxx"

namespace Iir {

static const char cutoffError[] = "The cutoff frequency needs to be below the Nyquist frequency.";
static const char cutoffNeg[] = "Cutoff frequency is negative.";

complex_t low_pass_transform::transform(complex_t c) {
    if (c == infinity()) { return complex_t(-1, 0); }

    // frequency transform
    c = f * c;

    // bilinear low pass transform
    return (1. + c) / (1. - c);
}

low_pass_transform::low_pass_transform(double fc, layout_base& digital, const layout_base& analog) {
    if (!(fc < 0.5)) { throw_invalid_argument(cutoffError); }
    if (fc < 0.0) { throw_invalid_argument(cutoffNeg); }

    digital.reset();

    // prewarp
    f = tan(doublePi * fc);

    const int numPoles = analog.get_num_poles();
    const int pairs = numPoles / 2;
    for (int i = 0; i < pairs; ++i) {
        const pole_zero_pair& pair = analog[i];
        digital.add_pole_zero_conjugate_pairs(transform(pair.poles.first), transform(pair.zeros.first));
    }

    if (numPoles & 1) {
        const pole_zero_pair& pair = analog[pairs];
        digital.add(transform(pair.poles.first), transform(pair.zeros.first));
    }

    digital.set_normal(analog.get_normal_w(), analog.get_normal_gain());
}

complex_t high_pass_transform::transform(complex_t c) {
    if (c == infinity()) { return complex_t(1, 0); }

    // frequency transform
    c = f * c;

    // bilinear high pass transform
    return -(1. + c) / (1. - c);
}

high_pass_transform::high_pass_transform(double fc, layout_base& digital, const layout_base& analog) {
    if (!(fc < 0.5)) { throw_invalid_argument(cutoffError); }
    if (fc < 0.0) { throw_invalid_argument(cutoffNeg); }

    digital.reset();

    // prewarp
    f = 1. / tan(doublePi * fc);

    const int numPoles = analog.get_num_poles();
    const int pairs = numPoles / 2;
    for (int i = 0; i < pairs; ++i) {
        const pole_zero_pair& pair = analog[i];
        digital.add_pole_zero_conjugate_pairs(transform(pair.poles.first), transform(pair.zeros.first));
    }

    if (numPoles & 1) {
        const pole_zero_pair& pair = analog[pairs];
        digital.add(transform(pair.poles.first), transform(pair.zeros.first));
    }

    digital.set_normal(doublePi - analog.get_normal_w(), analog.get_normal_gain());
}

band_pass_transform::band_pass_transform(
    double fc,
    double fw,
    layout_base& digital,
    const layout_base& analog
) {
    if (!(fc < 0.5)) { throw_invalid_argument(cutoffError); }
    if (fc < 0.0) { throw_invalid_argument(cutoffNeg); }

    digital.reset();

    const double ww = 2 * doublePi * fw;

    // pre-calcs
    wc2 = 2 * doublePi * fc - (ww / 2);
    wc = wc2 + ww;

    // what is this crap?
    if (wc2 < 1e-8) { wc2 = 1e-8; }
    if (wc > doublePi - 1e-8) { wc = doublePi - 1e-8; }

    a = cos((wc + wc2) * 0.5) / cos((wc - wc2) * 0.5);
    b = 1 / tan((wc - wc2) * 0.5);
    a2 = a * a;
    b2 = b * b;
    ab = a * b;
    ab_2 = 2 * ab;

    const int numPoles = analog.get_num_poles();
    const int pairs = numPoles / 2;
    for (int i = 0; i < pairs; ++i) {
        const pole_zero_pair& pair = analog[i];
        complex_pair p1 = transform(pair.poles.first);
        complex_pair z1 = transform(pair.zeros.first);

        digital.add_pole_zero_conjugate_pairs(p1.first, z1.first);
        digital.add_pole_zero_conjugate_pairs(p1.second, z1.second);
    }

    if (numPoles & 1) {
        complex_pair poles = transform(analog[pairs].poles.first);
        complex_pair zeros = transform(analog[pairs].zeros.first);

        digital.add(poles, zeros);
    }

    double wn = analog.get_normal_w();
    digital.set_normal(
        2 * atan(sqrt(tan((wc + wn) * 0.5) * tan((wc2 + wn) * 0.5))),
        analog.get_normal_gain()
    );
}

complex_pair band_pass_transform::transform(complex_t c) {
    if (c == infinity()) { return complex_pair(-1, 1); }

    c = (1. + c) / (1. - c); // bilinear

    complex_t v = 0;
    v = addmul(v, 4 * (b2 * (a2 - 1) + 1), c);
    v += 8 * (b2 * (a2 - 1) - 1);
    v *= c;
    v += 4 * (b2 * (a2 - 1) + 1);
    v = std::sqrt(v);

    complex_t u = -v;
    u = addmul(u, ab_2, c);
    u += ab_2;

    v = addmul(v, ab_2, c);
    v += ab_2;

    complex_t d = 0;
    d = addmul(d, 2 * (b - 1), c) + 2 * (1 + b);

    return complex_pair(u / d, v / d);
}

band_stop_transform::band_stop_transform(
    double fc,
    double fw,
    layout_base& digital,
    const layout_base& analog
) {
    if (!(fc < 0.5)) { throw_invalid_argument(cutoffError); }
    if (fc < 0.0) { throw_invalid_argument(cutoffNeg); }

    digital.reset();

    const double ww = 2 * doublePi * fw;

    wc2 = 2 * doublePi * fc - (ww / 2);
    wc = wc2 + ww;

    // this is crap
    if (wc2 < 1e-8) { wc2 = 1e-8; }
    if (wc > doublePi - 1e-8) { wc = doublePi - 1e-8; }

    a = cos((wc + wc2) * .5) / cos((wc - wc2) * .5);
    b = tan((wc - wc2) * .5);
    a2 = a * a;
    b2 = b * b;

    const int numPoles = analog.get_num_poles();
    const int pairs = numPoles / 2;
    for (int i = 0; i < pairs; ++i) {
        const pole_zero_pair& pair = analog[i];
        complex_pair p = transform(pair.poles.first);
        complex_pair z = transform(pair.zeros.first);

        // trick to get the conjugate
        if (z.second == z.first) { z.second = std::conj(z.first); }

        digital.add_pole_zero_conjugate_pairs(p.first, z.first);
        digital.add_pole_zero_conjugate_pairs(p.second, z.second);
    }

    if (numPoles & 1) {
        complex_pair poles = transform(analog[pairs].poles.first);
        complex_pair zeros = transform(analog[pairs].zeros.first);

        digital.add(poles, zeros);
    }

    if (fc < 0.25) { digital.set_normal(doublePi, analog.get_normal_gain()); }
    else { digital.set_normal(0, analog.get_normal_gain()); }
}

complex_pair band_stop_transform::transform(complex_t c) {
    if (c == infinity()) { c = -1; }
    else {
        c = (1. + c) / (1. - c); // bilinear
    }

    complex_t u(0);
    u = addmul(u, 4 * (b2 + a2 - 1), c);
    u += 8 * (b2 - a2 + 1);
    u *= c;
    u += 4 * (a2 + b2 - 1);
    u = std::sqrt(u);

    complex_t v = u * -.5;
    v += a;
    v = addmul(v, -a, c);

    u *= .5;
    u += a;
    u = addmul(u, -a, c);

    complex_t d(b + 1);
    d = addmul(d, b - 1, c);

    return complex_pair(u / d, v / d);
}

} // namespace Iir
