///
/// @file butterworth.hxx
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
/// @brief Filters with Butterworth response characteristics. The filter order is usually set via
/// the template parameter which reserves the correct space and is then automatically passed to the
/// setup function. Optionally one can also provde the filter order at setup time to force a lower
/// order than the default one.
///
namespace Butterworth {

///
/// @brief Analogue lowpass prototypes (s-plane)
///
class IIR_EXPORT AnalogLowPass : public LayoutBase {
public:
    AnalogLowPass();

    void design(const int numPoles);

private:
    int m_numPoles = 0;
};

///
/// @brief Analogue low shelf prototypes (s-plane)
///
class IIR_EXPORT AnalogLowShelf : public LayoutBase {
public:
    AnalogLowShelf();

    void design(int numPoles, double gainDb);

private:
    int m_numPoles = 0;
    double m_gainDb = 0.0;
};

struct IIR_EXPORT LowPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double cutoffFrequency);
};

struct IIR_EXPORT HighPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double cutoffFrequency);
};

struct IIR_EXPORT BandPassBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double centerFrequency, double widthFrequency);
};

struct IIR_EXPORT BandStopBase : PoleFilterBase<AnalogLowPass> {
    void setup(int order, double centerFrequency, double widthFrequency);
};

struct IIR_EXPORT LowShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(int order, double cutoffFrequency, double gainDb);
};

struct IIR_EXPORT HighShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(int order, double cutoffFrequency, double gainDb);
};

struct IIR_EXPORT BandShelfBase : PoleFilterBase<AnalogLowShelf> {
    void setup(int order, double centerFrequency, double widthFrequency, double gainDb);
};

//
// Filters for the user
//

///
/// @brief Butterworth Lowpass filter.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct LowPass : PoleFilter<LowPassBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    ///
    void setup(double sampleRate, double cutoffFrequency) {
        LowPassBase::setup(FilterOrder, cutoffFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowPassBase::setup(reqOrder, cutoffFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    ///
    void setupN(double cutoffFrequency) { LowPassBase::setup(FilterOrder, cutoffFrequency); }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    ///
    void setupN(int reqOrder, double cutoffFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowPassBase::setup(reqOrder, cutoffFrequency);
    }
};

///
/// @brief Butterworth Highpass filter.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct HighPass : PoleFilter<HighPassBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    ///
    void setup(double sampleRate, double cutoffFrequency) {
        HighPassBase::setup(FilterOrder, cutoffFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighPassBase::setup(reqOrder, cutoffFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    ///
    void setupN(double cutoffFrequency) { HighPassBase::setup(FilterOrder, cutoffFrequency); }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    ///
    void setupN(int reqOrder, double cutoffFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighPassBase::setup(reqOrder, cutoffFrequency);
    }
};

///
/// @brief Butterworth  Bandpass filter.
/// @param FilterOrder  Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandPass : PoleFilter<BandPassBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    ///
    void setup(double sampleRate, double centerFrequency, double widthFrequency) {
        BandPassBase::setup(FilterOrder, centerFrequency / sampleRate, widthFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    ///
    void setup(int reqOrder, double sampleRate, double centerFrequency, double widthFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandPassBase::setup(reqOrder, centerFrequency / sampleRate, widthFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass in normalised freq
    ///
    void setupN(double centerFrequency, double widthFrequency) {
        BandPassBase::setup(FilterOrder, centerFrequency, widthFrequency);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass in normalised freq
    ///
    void setupN(int reqOrder, double centerFrequency, double widthFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandPassBase::setup(reqOrder, centerFrequency, widthFrequency);
    }
};

///
/// @brief Butterworth Bandstop filter.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandStop : PoleFilter<BandStopBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the bandstop
    /// @param widthFrequency Width of the bandstop
    ///
    void setup(double sampleRate, double centerFrequency, double widthFrequency) {
        BandStopBase::setup(FilterOrder, centerFrequency / sampleRate, widthFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the bandstop
    /// @param widthFrequency Width of the bandstop
    ///
    void setup(int reqOrder, double sampleRate, double centerFrequency, double widthFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandStopBase::setup(reqOrder, centerFrequency / sampleRate, widthFrequency / sampleRate);
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandstop
    /// @param widthFrequency Normalised width of the bandstop
    ///
    void setupN(double centerFrequency, double widthFrequency) {
        BandStopBase::setup(FilterOrder, centerFrequency, widthFrequency);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandstop
    /// @param widthFrequency Normalised width of the bandstop
    ///
    void setupN(int reqOrder, double centerFrequency, double widthFrequency) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandStopBase::setup(reqOrder, centerFrequency, widthFrequency);
    }
};

///
/// @brief Butterworth low shelf filter: below the cutoff it has a specified gain and above the
/// cutoff the gain is 0 dB.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct LowShelf : PoleFilter<LowShelfBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb) {
        LowShelfBase::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double gainDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowShelfBase::setup(reqOrder, cutoffFrequency / sampleRate, gainDb);
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setupN(double cutoffFrequency, double gainDb) {
        LowShelfBase::setup(FilterOrder, cutoffFrequency, gainDb);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double gainDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        LowShelfBase::setup(reqOrder, cutoffFrequency, gainDb);
    }
};

///
/// @brief Butterworth high shelf filter.
/// Above the cutoff the filter has a specified gain and below it has 0 dB.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct HighShelf : PoleFilter<HighShelfBase, StateType, FilterOrder> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb) {
        HighShelfBase::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double gainDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighShelfBase::setup(reqOrder, cutoffFrequency / sampleRate, gainDb);
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setupN(double cutoffFrequency, double gainDb) {
        HighShelfBase::setup(FilterOrder, cutoffFrequency, gainDb);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain in dB of the filter in the passband
    ///
    void setupN(int reqOrder, double cutoffFrequency, double gainDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        HighShelfBase::setup(reqOrder, cutoffFrequency, gainDb);
    }
};

///
/// @brief Butterworth Bandshelf filter: it is a bandpass filter which amplifies at a specified
/// gain in dB the frequencies in the passband.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct BandShelf : PoleFilter<BandShelfBase, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the passband
    /// @param widthFrequency Width of the passband
    /// @param gainDb The gain in the passband
    ///
    void setup(double sampleRate, double centerFrequency, double widthFrequency, double gainDb) {
        BandShelfBase::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb
        );
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Centre frequency of the passband
    /// @param widthFrequency Width of the passband
    /// @param gainDb The gain in the passband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double gainDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandShelfBase::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb
        );
    }

    ///
    /// @brief Calculates the coefficients with the filter order provided by the instantiation
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the passband
    /// @param widthFrequency Width of the passband
    /// @param gainDb The gain in the passband
    ///
    void setupN(double centerFrequency, double widthFrequency, double gainDb) {
        BandShelfBase::setup(FilterOrder, centerFrequency, widthFrequency, gainDb);
    }

    ///
    /// @brief Calculates the coefficients
    /// @param reqOrder The actual order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the passband
    /// @param widthFrequency Width of the passband
    /// @param gainDb The gain in the passband
    ///
    void setupN(int reqOrder, double centerFrequency, double widthFrequency, double gainDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        BandShelfBase::setup(reqOrder, centerFrequency, widthFrequency, gainDb);
    }
};

} // namespace Butterworth
} // namespace Iir
