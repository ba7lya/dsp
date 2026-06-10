///
/// @file cascade.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "biquad.hxx"
#include "common.hxx"
#include "layout.hxx"
#include "math_supplement.hxx"

namespace Iir {

///
/// @brief Holds coefficients for a cascade of second order sections.
///
class IIR_EXPORT Cascade {
public:
    Cascade() = default;

    ///
    /// @brief To return the array from a function and to set it.
    /// Transmits number of stages and the pointer to the array.
    ///
    struct IIR_EXPORT Storage {
        Storage() = delete;

        Storage(const int maxNumBiquads, Biquad* const biquadArray)
            : maxStages(maxNumBiquads)
            , stageArray(biquadArray) {}

        const int maxStages = 0;
        Biquad* const stageArray = nullptr;
    };

    ///
    /// @brief Returns the number of Biquads kept here
    ///
    int getNumStages() const { return m_numStages; }

    ///
    /// @brief Returns a reference to a biquad
    ///
    const Biquad& operator[](int index) {
        if ((index < 0) || (index >= m_numStages)) {
            throw_invalid_argument("Index out of bounds.");
        }
        return m_stageArray[index];
    }

    ///
    /// @brief Calculate filter response at the given normalized frequency
    /// @param normalizedFrequency Frequency from 0 to 0.5 (Nyquist)
    ///
    complex_t response(double normalizedFrequency) const;

    ///
    /// @brief Returns a vector with all pole/zero pairs of the whole Biqad cascade
    ///
    std::vector<PoleZeroPair> getPoleZeros() const;

    void setCascadeStorage(const Storage& storage);

    void applyScale(double scale);

    void setLayout(const LayoutBase& proto);

private:
    int m_numStages = 0;
    int m_maxStages = 0;
    Biquad* m_stageArray = nullptr;
};

///
/// @brief Storage for Cascade: This holds a chain of 2nd order filters with its coefficients.
///
template<int MaxStages, class StateType>
class CascadeStages {
public:
    CascadeStages() = default;

    ///
    /// @brief Resets all biquads (i.e. the delay lines but not the coefficients)
    ///
    void reset() {
        for (auto& state : m_states) { state.reset(); }
    }

    ///
    /// @brief Sets the coefficients of the whole chain of biquads.
    /// @param sosCoefficients 2D array in Python style sos ordering: 0-2: FIR, 3-5: IIR coeff.
    ///
    void setup(const double (&sosCoefficients)[MaxStages][6]) {
        for (int i = 0; i < MaxStages; i++) {
            m_stages[i].setCoefficients(
                sosCoefficients[i][3],
                sosCoefficients[i][4],
                sosCoefficients[i][5],
                sosCoefficients[i][0],
                sosCoefficients[i][1],
                sosCoefficients[i][2]
            );
        }
    }

    ///
    /// @brief Filters one sample through the whole chain of biquads and return the result
    /// @param in Sample to be filtered
    /// @return filtered sample
    ///
    template<typename Sample>
    inline Sample filter(const Sample in) {
        double out = in;
        StateType* state = m_states;
        for (const auto& stage : m_stages) { out = (state++)->filter(out, stage); }
        return static_cast<Sample>(out);
    }

    ///
    /// @brief Returns the coefficients of the entire Biquad chain
    ///
    const Cascade::Storage getCascadeStorage() {
        const Cascade::Storage s(MaxStages, m_stages);
        return s;
    }

private:
    Biquad m_stages[MaxStages] = {};
    StateType m_states[MaxStages] = {};
};

} // namespace Iir
