// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file pattern_source.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#include "pattern_source.hxx"

namespace ba7lya::dsp {

pattern_source::pattern_source(const vec& pattern, int start_pos) {
    pat = pattern;
    pos = start_pos;

    // Calculate the mean and variance.
    // Note that the variance shall be normalied by N and not N-1 in this case
    mean = var = 0.0;
    for (int i = pat.size() - 1; i >= 0; i--) {
        mean += pat(i);
        var += pat(i) * pat(i);
    }
    mean /= pat.size();
    var /= pat.size();
    var -= mean * mean;
}

double pattern_source::sample() {
    double samp = pat(pos);
    if (pos >= pat.size() - 1) { pos = 0; }
    else { pos++; }
    return samp;
}

vec pattern_source::operator()(int n) {
    vec v(n);
    for (int i = 0; i < n; i++) { v(i) = sample(); }
    return v;
}

mat pattern_source::operator()(int h, int w) {
    mat m(h, w);
    int i, j;
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) { m(i, j) = sample(); }
    }
    return m;
}

} // namespace ba7lya::dsp
