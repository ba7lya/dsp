// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file layout.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "common.hxx"
#include "math_supplement.hxx"

///
/// Describes a filter as a collection of poles and zeros along with normalization information to
/// achieve a specified gain at a specified frequency. The poles and zeros may lie either in the s
/// or the z plane.
///
namespace Iir {

static const char errPoleisNaN[] = "Pole to add is NaN.";
static const char errZeroisNaN[] = "Zero to add is NaN.";

static const char errCantAdd2ndOrder[] = "Can't add 2nd order after a 1st order filter.";

static const char errPolesNotComplexConj[] = "Poles not complex conjugate.";
static const char errZerosNotComplexConj[] = "Zeros not complex conjugate.";

static const char pairIndexOutOfBounds[] = "Pair index out of bounds.";

///
/// Base uses pointers to reduce template instantiations
///
class IIR_EXPORT layout_base {
public:
    layout_base()
        : m_numPoles(0)
        , m_maxPoles(0)
        , m_pair(nullptr) {}

    layout_base(int maxPoles, pole_zero_pair* pairs)
        : m_numPoles(0)
        , m_maxPoles(maxPoles)
        , m_pair(pairs) {}

    void set_storage(const layout_base& other) {
        m_numPoles = 0;
        m_maxPoles = other.m_maxPoles;
        m_pair = other.m_pair;
    }

    void reset() { m_numPoles = 0; }

    int get_num_poles() const { return m_numPoles; }

    int get_max_poles() const { return m_maxPoles; }

    void add(const complex_t& pole, const complex_t& zero) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (Iir::is_nan(pole)) { throw_invalid_argument(errPoleisNaN); }
        if (Iir::is_nan(zero)) { throw_invalid_argument(errZeroisNaN); }
        m_pair[m_numPoles / 2] = pole_zero_pair(pole, zero);
        ++m_numPoles;
    }

    void add_pole_zero_conjugate_pairs(const complex_t& pole, const complex_t& zero) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (Iir::is_nan(pole)) { throw_invalid_argument(errPoleisNaN); }
        if (Iir::is_nan(zero)) { throw_invalid_argument(errZeroisNaN); }
        m_pair[m_numPoles / 2] = pole_zero_pair(pole, zero, std::conj(pole), std::conj(zero));
        m_numPoles += 2;
    }

    void add(const complex_pair& poles, const complex_pair& zeros) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (!poles.is_matched_pair()) { throw_invalid_argument(errPolesNotComplexConj); }
        if (!zeros.is_matched_pair()) { throw_invalid_argument(errZerosNotComplexConj); }
        m_pair[m_numPoles / 2] = pole_zero_pair(poles.first, zeros.first, poles.second, zeros.second);
        m_numPoles += 2;
    }

    const pole_zero_pair& get_pair(int pairIndex) const {
        if ((pairIndex < 0) || (pairIndex >= (m_numPoles + 1) / 2)) {
            throw_invalid_argument(pairIndexOutOfBounds);
        }
        return m_pair[pairIndex];
    }

    const pole_zero_pair& operator[](int pairIndex) const { return get_pair(pairIndex); }

    double get_normal_w() const { return m_normalW; }

    double get_normal_gain() const { return m_normalGain; }

    void set_normal(double w, double g) {
        m_normalW = w;
        m_normalGain = g;
    }

private:
    int m_numPoles = 0;
    int m_maxPoles = 0;
    pole_zero_pair* m_pair = nullptr;
    double m_normalW = 0;
    double m_normalGain = 1;
};

///
/// Storage for Layout
///
template<int MaxPoles>
class layout {
public:
    operator layout_base() { return layout_base(MaxPoles, m_pairs); }

private:
    pole_zero_pair m_pairs[(MaxPoles + 1) / 2] = {};
};

} // namespace Iir
