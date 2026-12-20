// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file state.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "biquad.hx"
#include "common.hxx"

#define DEFAULT_STATE direct_form_ii

namespace Iir {

///
/// State for applying a second order section to a sample using Direct Form I
///
/// Difference equation:
///
///  y[n] = (b0/a0)*x[n] + (b1/a0)*x[n-1] + (b2/a0)*x[n-2]
///                      - (a1/a0)*y[n-1] - (a2/a0)*y[n-2]
///
class IIR_EXPORT direct_form_i {
public:
    direct_form_i() = default;

    void reset() {
        m_x1 = 0;
        m_x2 = 0;
        m_y1 = 0;
        m_y2 = 0;
    }

    inline double filter(const double in, const biquad& s) {
        const double out
            = s.m_b0 * in + s.m_b1 * m_x1 + s.m_b2 * m_x2 - s.m_a1 * m_y1 - s.m_a2 * m_y2;
        m_x2 = m_x1;
        m_y2 = m_y1;
        m_x1 = in;
        m_y1 = out;

        return out;
    }

protected:
    double m_x2 = 0.0; // x[n-2]
    double m_y2 = 0.0; // y[n-2]
    double m_x1 = 0.0; // x[n-1]
    double m_y1 = 0.0; // y[n-1]
};

///
/// State for applying a second order section to a sample using Direct Form II
///
/// Difference equation:
///
///  v[n] =         x[n] - (a1/a0)*v[n-1] - (a2/a0)*v[n-2]
///  y(n) = (b0/a0)*v[n] + (b1/a0)*v[n-1] + (b2/a0)*v[n-2]
///
///
class IIR_EXPORT direct_form_ii {
public:
    direct_form_ii() = default;

    void reset() {
        m_v1 = 0.0;
        m_v2 = 0.0;
    }

    inline double filter(const double in, const biquad& s) {
        const double w = in - s.m_a1 * m_v1 - s.m_a2 * m_v2;
        const double out = s.m_b0 * w + s.m_b1 * m_v1 + s.m_b2 * m_v2;

        m_v2 = m_v1;
        m_v1 = w;

        return out;
    }

private:
    double m_v1 = 0.0; // v[-1]
    double m_v2 = 0.0; // v[-2]
};

class IIR_EXPORT transposed_direct_form_ii {
public:
    transposed_direct_form_ii() = default;

    void reset() {
        m_s1 = 0.0;
        m_s1_1 = 0.0;
        m_s2 = 0.0;
        m_s2_1 = 0.0;
    }

    inline double filter(const double in, const biquad& s) {
        const double out = m_s1_1 + s.m_b0 * in;
        m_s1 = m_s2_1 + s.m_b1 * in - s.m_a1 * out;
        m_s2 = s.m_b2 * in - s.m_a2 * out;
        m_s1_1 = m_s1;
        m_s2_1 = m_s2;

        return out;
    }

private:
    double m_s1 = 0.0;
    double m_s1_1 = 0.0;
    double m_s2 = 0.0;
    double m_s2_1 = 0.0;
};

} // namespace Iir
