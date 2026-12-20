// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file chebyshev1.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "chebyshev1.hxx"

#include "common.hxx"

namespace Iir {
namespace ChebyshevI {

analog_low_pass::analog_low_pass()
    : m_numPoles(-1) {}

void analog_low_pass::design(int numPoles, double rippleDb) {
    if (m_numPoles != numPoles || m_rippleDb != rippleDb) {
        m_numPoles = numPoles;
        m_rippleDb = rippleDb;

        reset();

        const double eps = std::sqrt(1. / std::exp(-rippleDb * 0.1 * doubleLn10) - 1);
        const double v0 = asinh(1 / eps) / numPoles;
        const double sinh_v0 = -sinh(v0);
        const double cosh_v0 = cosh(v0);

        const double n2 = 2 * numPoles;
        const int pairs = numPoles / 2;
        for (int i = 0; i < pairs; ++i) {
            const int k = 2 * i + 1 - numPoles;
            double a = sinh_v0 * cos(k * doublePi / n2);
            double b = cosh_v0 * sin(k * doublePi / n2);

            add_pole_zero_conjugate_pairs(complex_t(a, b), infinity());
        }

        if (numPoles & 1) {
            add(complex_t(sinh_v0, 0), infinity());
            set_normal(0, 1);
        }
        else { set_normal(0, pow(10, -rippleDb / 20.)); }
    }
}

//
// Chebyshev Type I low pass shelf prototype
// From "High-Order Digital Parametric Equalizer Design"
// Sophocles J. Orfanidis
// http://www.ece.rutgers.edu/~orfanidi/ece521/hpeq.pdf
//

analog_low_shelf::analog_low_shelf() { set_normal(doublePi, 1); }

void analog_low_shelf::design(int numPoles, double gainDb, double rippleDb) {
    if (m_numPoles != numPoles || m_rippleDb != rippleDb || m_gainDb != gainDb) {
        m_numPoles = numPoles;
        m_rippleDb = rippleDb;
        m_gainDb = gainDb;

        reset();

        gainDb = -gainDb;

        if (rippleDb >= fabs(gainDb)) { rippleDb = fabs(gainDb); }
        if (gainDb < 0) { rippleDb = -rippleDb; }

        const double G = std::pow(10., gainDb / 20.0);
        const double Gb = std::pow(10., (gainDb - rippleDb) / 20.0);
        const double G0 = 1;
        const double g0 = pow(G0, 1. / numPoles);

        double eps;
        if (Gb != G0) { eps = sqrt((G * G - Gb * Gb) / (Gb * Gb - G0 * G0)); }
        else {
            eps = G - 1; // TODO: This is surely wrong
        }

        const double b = pow(G / eps + Gb * sqrt(1 + 1 / (eps * eps)), 1. / numPoles);
        const double u = log(b / g0);
        const double v = log(pow(1. / eps + sqrt(1 + 1 / (eps * eps)), 1. / numPoles));

        const double sinh_u = sinh(u);
        const double sinh_v = sinh(v);
        const double cosh_u = cosh(u);
        const double cosh_v = cosh(v);
        const double n2 = 2 * numPoles;
        const int pairs = numPoles / 2;
        for (int i = 1; i <= pairs; ++i) {
            const double a = doublePi * (2 * i - 1) / n2;
            const double sn = sin(a);
            const double cs = cos(a);
            add_pole_zero_conjugate_pairs(
                complex_t(-sn * sinh_u, cs * cosh_u),
                complex_t(-sn * sinh_v, cs * cosh_v)
            );
        }

        if (numPoles & 1) { add(-sinh_u, -sinh_v); }
    }
}

void low_pass_base::setup(int order, double cutoffFrequency, double rippleDb) {
    m_analogProto.design(order, rippleDb);

    low_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void high_pass_base::setup(int order, double cutoffFrequency, double rippleDb) {
    m_analogProto.design(order, rippleDb);

    high_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void band_pass_base::setup(
    int order,
    double centerFrequency,
    double widthFrequency,
    double rippleDb
) {
    m_analogProto.design(order, rippleDb);

    band_pass_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void band_stop_base::setup(
    int order,
    double centerFrequency,
    double widthFrequency,
    double rippleDb
) {
    m_analogProto.design(order, rippleDb);

    band_stop_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void low_shelf_base::setup(int order, double cutoffFrequency, double gainDb, double rippleDb) {
    m_analogProto.design(order, gainDb, rippleDb);

    low_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void high_shelf_base::setup(int order, double cutoffFrequency, double gainDb, double rippleDb) {
    m_analogProto.design(order, gainDb, rippleDb);

    high_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);

    cascade::set_layout(m_digitalProto);
}

void band_shelf_base::setup(
    int order,
    double centerFrequency,
    double widthFrequency,
    double gainDb,
    double rippleDb
) {
    m_analogProto.design(order, gainDb, rippleDb);

    band_pass_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);

    m_digitalProto.set_normal((centerFrequency < 0.25) ? doublePi : 0, 1);

    cascade::set_layout(m_digitalProto);
}

} // namespace ChebyshevI
} // namespace Iir
