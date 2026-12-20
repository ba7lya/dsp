// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file cascade.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#include "cascade.hxx"

#include "common.hxx"

static const char maxFError[] = "The normalised frequency needs to be =< 0.5.";
static const char minFError[] = "The normalised frequency needs to be >= 0.";

#include <iostream>

namespace Iir {

void cascade::set_cascade_storage(const storage& storage) {
    m_numStages = 0; // fixme
    m_maxStages = storage.maxStages;
    m_stageArray = storage.stageArray;
}

complex_t cascade::response(double normalizedFrequency) const {
    if (normalizedFrequency > 0.5) { throw_invalid_argument(maxFError); }
    if (normalizedFrequency < 0.0) { throw_invalid_argument(minFError); }
    double w = 2 * doublePi * normalizedFrequency;
    const complex_t czn1 = std::polar(1., -w);
    const complex_t czn2 = std::polar(1., -2 * w);
    complex_t ch(1);
    complex_t cbot(1);

    const biquad* stage = m_stageArray;
    for (int i = m_numStages; --i >= 0; ++stage) {
        complex_t cb(1);
        complex_t ct(stage->get_b0() / stage->get_a0());
        ct = addmul(ct, stage->get_b1() / stage->get_a0(), czn1);
        ct = addmul(ct, stage->get_b2() / stage->get_a0(), czn2);
        cb = addmul(cb, stage->get_a1() / stage->get_a0(), czn1);
        cb = addmul(cb, stage->get_a2() / stage->get_a0(), czn2);
        ch *= ct;
        cbot *= cb;
    }

    return ch / cbot;
}

std::vector<pole_zero_pair> cascade::get_pole_zeros() const {
    std::vector<pole_zero_pair> vpz;
    vpz.reserve((unsigned long)m_numStages);

    const biquad* stage = m_stageArray;
    for (int i = m_numStages; --i >= 0;) {
        biquad_pole_state bps(*stage++);
        vpz.push_back(bps);
    }

    return vpz;
}

void cascade::apply_scale(double scale) {
    if (m_numStages < 1) { return; }
    m_stageArray->apply_scale(scale);
}

void cascade::set_layout(const layout_base& proto) {
    const int numPoles = proto.get_num_poles();
    m_numStages = (numPoles + 1) / 2;
    if (m_numStages > m_maxStages) {
        throw_invalid_argument("Number of stages is larger than the max stages.");
    }

    biquad* stage = m_stageArray;
    for (int i = 0; i < m_maxStages; ++i, ++stage) { stage->set_identity(); }

    stage = m_stageArray;
    for (int i = 0; i < m_numStages; ++i, ++stage) { stage->set_pole_zero_pair(proto[i]); }

    apply_scale(proto.get_normal_gain() / std::abs(response(proto.get_normal_w() / (2 * doublePi))));
}

} // namespace Iir
