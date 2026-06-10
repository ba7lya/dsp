///
/// @file chebyshev1.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "cascade.hxx"
#include "common.hxx"
#include "pole_filter.hxx"
#include "state.hxx"

namespace Iir {

///
/// Filters with Chebyshev response characteristics.
/// The last parameter defines the passband ripple in decibel.
///
namespace ChebyshevI {

///
/// Analog lowpass prototypes (s-plane)
///
class IIR_EXPORT AnalogLowPass : public LayoutBase {
public:
    AnalogLowPass();

    void design(const int numPoles, double rippleDb);

private:
    int m_numPoles = 0;
    double m_rippleDb = 0.0;
};

///
/// Analog lowpass shelf prototype (s-plane)
///
class IIR_EXPORT AnalogLowShelf : public LayoutBase {
public:
    AnalogLowShelf();

    void design(int numPoles, double gainDb, double rippleDb);

private:
    int m_numPoles = 0;
    double m_rippleDb = 0.0;
    double m_gainDb = 0.0;
};

struct IIR_EXPORT LowPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double cutoffFrequency, double rippleDb);
};

struct IIR_EXPORT HighPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double cutoffFrequency, double rippleDb);
};

struct IIR_EXPORT BandPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double centerFrequency, double widthFrequency, double rippleDb);
};

struct IIR_EXPORT BandStopBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double centerFrequency, double widthFrequency, double rippleDb);
};

struct IIR_EXPORT LowShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(int order, double cutoffFrequency, double gainDb, double rippleDb);
};

struct IIR_EXPORT HighShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(int order, double cutoffFrequency, double gainDb, double rippleDb);
};

struct IIR_EXPORT BandShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(
        int order,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double rippleDb
    );
};

//
// Userland filters
//

///
/// @brief ChebyshevI lowpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct LowPass : PoleFilter<LowPassBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double rippleDb) {
        LowPassBase::setup(FilterOrder, cutoffFrequency / sampleRate, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowPassBase::setup(reqOrder, cutoffFrequency / sampleRate, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double cutoffFrequency, double rippleDb) {
        LowPassBase::setup(FilterOrder, cutoffFrequency, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowPassBase::setup(reqOrder, cutoffFrequency, rippleDb);
    }
};

///
/// @brief ChebyshevI highpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct HighPass : PoleFilter<HighPassBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double rippleDb) {
        HighPassBase::setup(FilterOrder, cutoffFrequency / sampleRate, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighPassBase::setup(reqOrder, cutoffFrequency / sampleRate, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double cutoffFrequency, double rippleDb) {
        HighPassBase::setup(FilterOrder, cutoffFrequency, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighPassBase::setup(reqOrder, cutoffFrequency, rippleDb);
    }
};

///
/// @brief ChebyshevI bandpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandPass : PoleFilter<BandPassBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Frequency with of the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double centerFrequency, double widthFrequency, double rippleDb) {
        BandPassBase::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Frequency with of the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandPassBase::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param centerFrequency Normalised center frequency (0..1/2) of the bandpass
    /// @param widthFrequency Frequency with of the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double centerFrequency, double widthFrequency, double rippleDb) {
        BandPassBase::setup(FilterOrder, centerFrequency, widthFrequency, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param centerFrequency Normalised center frequency (0..1/2) of the bandpass
    /// @param widthFrequency Frequency with of the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double centerFrequency, double widthFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandPassBase::setup(reqOrder, centerFrequency, widthFrequency, rippleDb);
    }
};

///
/// @brief ChebyshevI bandstop filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandStop : PoleFilter<BandStopBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the notch
    /// @param widthFrequency Frequency with of the notch
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double centerFrequency, double widthFrequency, double rippleDb) {
        BandStopBase::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the notch
    /// @param widthFrequency Frequency with of the notch
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandStopBase::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the notch
    /// @param widthFrequency Frequency width of the notch
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double centerFrequency, double widthFrequency, double rippleDb) {
        BandStopBase::setup(FilterOrder, centerFrequency, widthFrequency, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the notch
    /// @param widthFrequency Frequency width of the notch
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double centerFrequency, double widthFrequency, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandStopBase::setup(reqOrder, centerFrequency, widthFrequency, rippleDb);
    }
};

///
/// @brief ChebyshevI low shelf filter. Specified gain in the passband. Otherwise 0 dB.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct LowShelf : PoleFilter<LowShelfBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double rippleDb) {
        LowShelfBase::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double cutoffFrequency,
        double gainDb,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowShelfBase::setup(reqOrder, cutoffFrequency / sampleRate, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double cutoffFrequency, double gainDb, double rippleDb) {
        LowShelfBase::setup(FilterOrder, cutoffFrequency, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double gainDb, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowShelfBase::setup(reqOrder, cutoffFrequency, gainDb, rippleDb);
    }
};

///
/// @brief ChebyshevI high shelf filter. Specified gain in the passband. Otherwise 0 dB.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct HighShelf : PoleFilter<HighShelfBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double rippleDb) {
        HighShelfBase::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double cutoffFrequency,
        double gainDb,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighShelfBase::setup(reqOrder, cutoffFrequency / sampleRate, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(double cutoffFrequency, double gainDb, double rippleDb) {
        HighShelfBase::setup(FilterOrder, cutoffFrequency, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in the passband
    /// @param rippleDb Permitted ripples in dB in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double gainDb, double rippleDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighShelfBase::setup(reqOrder, cutoffFrequency, gainDb, rippleDb);
    }
};

///
/// @brief ChebyshevI bandshelf filter. Specified gain in the passband. Otherwise 0 dB.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandShelf : PoleFilter<BandShelfBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the passband
    /// @param widthFrequency Width of the passband.
    /// @param gainDb Gain in the passband. The stopband has 0 dB.
    /// @param rippleDb Permitted ripples in dB in the passband.
    ///
    void setup(
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double rippleDb
    ) {
        BandShelfBase::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the passband
    /// @param widthFrequency Width of the passband.
    /// @param gainDb Gain in the passband. The stopband has 0 dB.
    /// @param rippleDb Permitted ripples in dB in the passband.
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandShelfBase::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb,
            rippleDb
        );
    }

    ///
    /// @brief Calculates the coefficients of the filter at the order FilterOrder
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the passband
    /// @param widthFrequency Width of the passband.
    /// @param gainDb Gain in the passband. The stopband has 0 dB.
    /// @param rippleDb Permitted ripples in dB in the passband.
    ///
    void setupN(double centerFrequency, double widthFrequency, double gainDb, double rippleDb) {
        BandShelfBase::setup(FilterOrder, centerFrequency, widthFrequency, gainDb, rippleDb);
    }

    ///
    /// @brief Calculates the coefficients of the filter at specified order
    /// @param reqOrder Actual order for the filter calculations
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the passband
    /// @param widthFrequency Width of the passband.
    /// @param gainDb Gain in the passband. The stopband has 0 dB.
    /// @param rippleDb Permitted ripples in dB in the passband.
    ///
    void setupN(
        int reqOrder,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double rippleDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandShelfBase::setup(reqOrder, centerFrequency, widthFrequency, gainDb, rippleDb);
    }
};

} // namespace ChebyshevI
} // namespace Iir
