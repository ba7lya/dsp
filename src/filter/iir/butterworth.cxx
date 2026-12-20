// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file butterworth.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "butterworth.hx"

#include "common.hxx"

namespace Iir {
namespace Butterworth {

analog_low_pass::analog_low_pass()
    : m_numPoles(-1) {
    set_normal(0, 1);
}

void analog_low_pass::design(int numPoles) {
    if (m_numPoles != numPoles) {
        m_numPoles = numPoles;

        reset();

        const double n2 = 2 * numPoles;
        const int pairs = numPoles / 2;
        for (int i = 0; i < pairs; ++i) {
            complex_t c = std::polar(1., doublePi_2 + (2 * i + 1) * doublePi / n2);
            add_pole_zero_conjugate_pairs(c, infinity());
        }

        if (numPoles & 1) { add(-1, infinity()); }
    }
}

analog_low_shelf::analog_low_shelf()
    : m_numPoles(-1) {
    set_normal(doublePi, 1);
}

void analog_low_shelf::design(int numPoles, double gainDb) {
    if (m_numPoles != numPoles || m_gainDb != gainDb) {
        m_numPoles = numPoles;
        m_gainDb = gainDb;

        reset();

        const double n2 = numPoles * 2;
        const double g = pow(pow(10., gainDb / 20), 1. / n2);
        const double gp = -1. / g;
        const double gz = -g;

        const int pairs = numPoles / 2;
        for (int i = 1; i <= pairs; ++i) {
            const double theta = doublePi * (0.5 - (2 * i - 1) / n2);
            add_pole_zero_conjugate_pairs(std::polar(gp, theta), std::polar(gz, theta));
        }

        if (numPoles & 1) { add(gp, gz); }
    }
}

void low_pass_base::setup(int order, double cutoffFrequency) {
    m_analogProto.design(order);
    low_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void high_pass_base::setup(int order, double cutoffFrequency) {
    m_analogProto.design(order);
    high_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void band_pass_base::setup(int order, double centerFrequency, double widthFrequency) {
    m_analogProto.design(order);
    band_pass_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void band_stop_base::setup(int order, double centerFrequency, double widthFrequency) {
    m_analogProto.design(order);
    band_stop_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void low_shelf_base::setup(int order, double cutoffFrequency, double gainDb) {
    m_analogProto.design(order, gainDb);
    low_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void high_shelf_base::setup(int order, double cutoffFrequency, double gainDb) {
    m_analogProto.design(order, gainDb);
    high_pass_transform(cutoffFrequency, m_digitalProto, m_analogProto);
    cascade::set_layout(m_digitalProto);
}

void band_shelf_base::setup(int order, double centerFrequency, double widthFrequency, double gainDb) {
    m_analogProto.design(order, gainDb);
    band_pass_transform(centerFrequency, widthFrequency, m_digitalProto, m_analogProto);

    // HACK!
    m_digitalProto.set_normal((centerFrequency < 0.25) ? doublePi : 0, 1);
    cascade::set_layout(m_digitalProto);
}

} // namespace Butterworth
} // namespace Iir
