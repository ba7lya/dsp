///
/// @file biquad.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "common.hxx"
#include "math_supplement.hxx"
#include "types.hxx"

namespace Iir {

struct IIR_EXPORT BiquadPoleState;

///
/// @brief Holds coefficients for a second order Infinite Impulse Response digital filter. This is
/// the building block for all IIR filters.
///
class IIR_EXPORT Biquad {
public:
    Biquad() = default;

    ///
    /// @brief Calculate filter response at the given normalized frequency and return the complex
    /// response.
    ///
    complex_t response(double normalizedFrequency) const;

    ///
    /// @brief Returns the pole / zero Pairs as a vector.
    ///
    std::vector<PoleZeroPair> getPoleZeros() const;

    ///
    /// @brief Returns 1st IIR coefficient (usually one)
    ///
    double getA0() const { return m_a0; }

    ///
    /// @brief Returns 2nd IIR coefficient
    ///
    double getA1() const { return m_a1 * m_a0; }

    ///
    /// @brief Returns 3rd IIR coefficient
    ///
    double getA2() const { return m_a2 * m_a0; }

    ///
    /// @brief Returns 1st FIR coefficient
    ///
    double getB0() const { return m_b0 * m_a0; }

    ///
    /// @brief Returns 2nd FIR coefficient
    ///
    double getB1() const { return m_b1 * m_a0; }

    ///
    /// @brief Returns 3rd FIR coefficient
    ///
    double getB2() const { return m_b2 * m_a0; }

    ///
    /// @brief Filter a sample with the coefficients provided here and the State provided as an
    /// argument.
    /// @param s The sample to be filtered.
    /// @param state The Delay lines (instance of a state from State.h)
    /// @return The filtered sample.
    ///
    template<class StateType>
    inline double filter(double s, StateType& state) const {
        return state.filter(s, *this);
    }

public:
    ///
    /// @brief Sets all coefficients
    /// @param a0 1st IIR coefficient
    /// @param a1 2nd IIR coefficient
    /// @param a2 3rd IIR coefficient
    /// @param b0 1st FIR coefficient
    /// @param b1 2nd FIR coefficient
    /// @param b2 3rd FIR coefficient
    ///
    void setCoefficients(double a0, double a1, double a2, double b0, double b1, double b2);

    ///
    /// @brief Sets one (real) pole and zero. Throws exception if imaginary components.
    ///
    void setOnePole(complex_t pole, complex_t zero);

    ///
    /// @brief Sets two poles/zoes as a pair. Needs to be complex conjugate.
    ///
    void setTwoPole(complex_t pole1, complex_t zero1, complex_t pole2, complex_t zero2);

    ///
    /// @brief Sets a complex conjugate pair
    ///
    void setPoleZeroPair(const PoleZeroPair& pair) {
        if (pair.isSinglePole()) { setOnePole(pair.poles.first, pair.zeros.first); }
        else {
            setTwoPole(pair.poles.first, pair.zeros.first, pair.poles.second, pair.zeros.second);
        }
    }

    void setPoleZeroForm(const BiquadPoleState& bps);

    ///
    /// @brief Sets the coefficiens as pass through. (b0=1,a0=1, rest zero)
    ///
    void setIdentity();

    ///
    /// @brief Performs scaling operation on the FIR coefficients
    /// @param scale Mulitplies the coefficients b0,b1,b2 with the scaling factor scale.
    ///
    void applyScale(double scale);

public:
    double m_a0 = 1.0;
    double m_a1 = 0.0;
    double m_a2 = 0.0;
    double m_b1 = 0.0;
    double m_b2 = 0.0;
    double m_b0 = 1.0;
};

///
/// @brief Expresses a biquad as a pair of pole/zeros, with gain values so that the coefficients can
/// be reconstructed precisely.
///
struct IIR_EXPORT BiquadPoleState : PoleZeroPair {
    BiquadPoleState() = default;

    explicit BiquadPoleState(const Biquad& s);

    double gain = 1.0;
};

} // namespace Iir
