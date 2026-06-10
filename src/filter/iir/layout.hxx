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
class IIR_EXPORT LayoutBase {
public:
    LayoutBase()
        : m_numPoles(0)
        , m_maxPoles(0)
        , m_pair(nullptr) {}

    LayoutBase(int maxPoles, PoleZeroPair* pairs)
        : m_numPoles(0)
        , m_maxPoles(maxPoles)
        , m_pair(pairs) {}

    void setStorage(const LayoutBase& other) {
        m_numPoles = 0;
        m_maxPoles = other.m_maxPoles;
        m_pair = other.m_pair;
    }

    void reset() { m_numPoles = 0; }

    int getNumPoles() const { return m_numPoles; }

    int getMaxPoles() const { return m_maxPoles; }

    void add(const complex_t& pole, const complex_t& zero) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (Iir::is_nan(pole)) { throw_invalid_argument(errPoleisNaN); }
        if (Iir::is_nan(zero)) { throw_invalid_argument(errZeroisNaN); }
        m_pair[m_numPoles / 2] = PoleZeroPair(pole, zero);
        ++m_numPoles;
    }

    void addPoleZeroConjugatePairs(const complex_t& pole, const complex_t& zero) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (Iir::is_nan(pole)) { throw_invalid_argument(errPoleisNaN); }
        if (Iir::is_nan(zero)) { throw_invalid_argument(errZeroisNaN); }
        m_pair[m_numPoles / 2] = PoleZeroPair(pole, zero, std::conj(pole), std::conj(zero));
        m_numPoles += 2;
    }

    void add(const ComplexPair& poles, const ComplexPair& zeros) {
        if (m_numPoles & 1) { throw_invalid_argument(errCantAdd2ndOrder); }
        if (!poles.isMatchedPair()) { throw_invalid_argument(errPolesNotComplexConj); }
        if (!zeros.isMatchedPair()) { throw_invalid_argument(errZerosNotComplexConj); }
        m_pair[m_numPoles / 2] = PoleZeroPair(poles.first, zeros.first, poles.second, zeros.second);
        m_numPoles += 2;
    }

    const PoleZeroPair& getPair(int pairIndex) const {
        if ((pairIndex < 0) || (pairIndex >= (m_numPoles + 1) / 2)) {
            throw_invalid_argument(pairIndexOutOfBounds);
        }
        return m_pair[pairIndex];
    }

    const PoleZeroPair& operator[](int pairIndex) const { return getPair(pairIndex); }

    double getNormalW() const { return m_normalW; }

    double getNormalGain() const { return m_normalGain; }

    void setNormal(double w, double g) {
        m_normalW = w;
        m_normalGain = g;
    }

private:
    int m_numPoles = 0;
    int m_maxPoles = 0;
    PoleZeroPair* m_pair = nullptr;
    double m_normalW = 0;
    double m_normalGain = 1;
};

///
/// Storage for Layout
///
template<int MaxPoles>
class Layout {
public:
    operator LayoutBase() { return LayoutBase(MaxPoles, m_pairs); }

private:
    PoleZeroPair m_pairs[(MaxPoles + 1) / 2] = {};
};

} // namespace Iir
