// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file chebyshev2.hxx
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
/// @brief Filters with ChebyshevII response characteristics. The last parameter defines the minimal
/// stopband rejection requested. Generally there will be frequencies where the rejection is much
/// better but this parameter guarantees that the rejection is at least as specified.
///
namespace ChebyshevII {

///
/// @brief Analogue lowpass prototype (s-plane)
///
class IIR_EXPORT analog_low_pass : public layout_base {
public:
    analog_low_pass();

    void design(const int numPoles, double stopBandDb);

private:
    int m_numPoles = 0;
    double m_stopBandDb = 0.0;
};

///
/// @brief Analogue shelf lowpass prototype (s-plane)
///
class IIR_EXPORT analog_low_shelf : public layout_base {
public:
    analog_low_shelf();

    void design(int numPoles, double gainDb, double stopBandDb);

private:
    int m_numPoles = 0;
    double m_stopBandDb = 0.0;
    double m_gainDb = 0.0;
};

struct IIR_EXPORT low_pass_base : pole_filter_base<analog_low_pass> {
    void setup(int order, double cutoffFrequency, double stopBandDb);
};

struct IIR_EXPORT high_pass_base : pole_filter_base<analog_low_pass> {
    void setup(int order, double cutoffFrequency, double stopBandDb);
};

struct IIR_EXPORT band_pass_base : pole_filter_base<analog_low_pass> {
    void setup(int order, double centerFrequency, double widthFrequency, double stopBandDb);
};

struct IIR_EXPORT band_stop_base : pole_filter_base<analog_low_pass> {
    void setup(int order, double centerFrequency, double widthFrequency, double stopBandDb);
};

struct IIR_EXPORT low_shelf_base : pole_filter_base<analog_low_shelf> {
    void setup(int order, double cutoffFrequency, double gainDb, double stopBandDb);
};

struct IIR_EXPORT high_shelf_base : pole_filter_base<analog_low_shelf> {
    void setup(int order, double cutoffFrequency, double gainDb, double stopBandDb);
};

struct IIR_EXPORT band_shelf_base : pole_filter_base<analog_low_shelf> {
    void setup(
        int order,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double stopBandDb
    );
};

//
// Userland filters
//

///
/// @brief ChebyshevII lowpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct low_pass : pole_filter<low_pass_base, StateType, FilterOrder> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(double sampleRate, double cutoffFrequency, double stopBandDb) {
        low_pass_base::setup(FilterOrder, cutoffFrequency / sampleRate, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        low_pass_base::setup(reqOrder, cutoffFrequency / sampleRate, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double cutoffFrequency, double stopBandDb) {
        low_pass_base::setup(FilterOrder, cutoffFrequency, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double cutoffFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        low_pass_base::setup(reqOrder, cutoffFrequency, stopBandDb);
    }
};

///
/// ChebyshevII highpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct high_pass : pole_filter<high_pass_base, StateType, FilterOrder> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(double sampleRate, double cutoffFrequency, double stopBandDb) {
        high_pass_base::setup(FilterOrder, cutoffFrequency / sampleRate, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(int reqOrder, double sampleRate, double cutoffFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        high_pass_base::setup(reqOrder, cutoffFrequency / sampleRate, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double cutoffFrequency, double stopBandDb) {
        high_pass_base::setup(FilterOrder, cutoffFrequency, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double cutoffFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        high_pass_base::setup(reqOrder, cutoffFrequency, stopBandDb);
    }
};

///
/// ChebyshevII bandpass filter
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct band_pass : pole_filter<band_pass_base, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double stopBandDb
    ) {
        band_pass_base::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_pass_base::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double centerFrequency, double widthFrequency, double stopBandDb) {
        band_pass_base::setup(FilterOrder, centerFrequency, widthFrequency, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double centerFrequency, double widthFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_pass_base::setup(reqOrder, centerFrequency, widthFrequency, stopBandDb);
    }
};

///
/// ChebyshevII bandstop filter.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct band_stop : pole_filter<band_stop_base, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandstop
    /// @param widthFrequency Width of the bandstop
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double stopBandDb
    ) {
        band_stop_base::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandstop
    /// @param widthFrequency Width of the bandstop
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_stop_base::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandstop
    /// @param widthFrequency Width of the bandstop
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double centerFrequency, double widthFrequency, double stopBandDb) {
        band_stop_base::setup(FilterOrder, centerFrequency, widthFrequency, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandstop
    /// @param widthFrequency Width of the bandstop
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double centerFrequency, double widthFrequency, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_stop_base::setup(reqOrder, centerFrequency, widthFrequency, stopBandDb);
    }
};

///
/// ChebyshevII low shelf filter. Specified gain in the passband and 0dB in the stopband.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct low_shelf : pole_filter<low_shelf_base, StateType, FilterOrder> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain of the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double stopBandDb) {
        low_shelf_base::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param gainDb Gain of the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double cutoffFrequency,
        double gainDb,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        low_shelf_base::setup(reqOrder, cutoffFrequency / sampleRate, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain of the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double cutoffFrequency, double gainDb, double stopBandDb) {
        low_shelf_base::setup(FilterOrder, cutoffFrequency, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double cutoffFrequency, double gainDb, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        low_shelf_base::setup(reqOrder, cutoffFrequency, gainDb, stopBandDb);
    }
};

///
/// ChebyshevII high shelf filter. Specified gain in the passband and 0dB in the stopband.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct high_shelf : pole_filter<high_shelf_base, StateType, FilterOrder> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double stopBandDb) {
        high_shelf_base::setup(FilterOrder, cutoffFrequency / sampleRate, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency.
    /// @param gainDb Gain the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double cutoffFrequency,
        double gainDb,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        high_shelf_base::setup(reqOrder, cutoffFrequency / sampleRate, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double cutoffFrequency, double gainDb, double stopBandDb) {
        high_shelf_base::setup(FilterOrder, cutoffFrequency, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param gainDb Gain the passbard. The stopband has 0 dB gain.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(int reqOrder, double cutoffFrequency, double gainDb, double stopBandDb) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        high_shelf_base::setup(reqOrder, cutoffFrequency, gainDb, stopBandDb);
    }
};

///
/// ChebyshevII bandshelf filter. Bandpass with specified gain and 0 dB gain in the stopband.
/// @param FilterOrder Reserves memory for a filter of the order FilterOrder
/// @param StateType The filter topology: DirectFormI, DirectFormII, ...
///
template<int FilterOrder = DEFAULT_FILTER_ORDER, class StateType = DEFAULT_STATE>
struct band_shelf : pole_filter<band_shelf_base, StateType, FilterOrder, FilterOrder * 2> {
    ///
    /// Calculates the coefficients of the filter
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param gainDb Gain in the passband. The stopband has always 0dB.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double stopBandDb
    ) {
        band_shelf_base::setup(
            FilterOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param gainDb Gain in the passband. The stopband has always 0dB.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup(
        int reqOrder,
        double sampleRate,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_shelf_base::setup(
            reqOrder,
            centerFrequency / sampleRate,
            widthFrequency / sampleRate,
            gainDb,
            stopBandDb
        );
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param gainDb Gain in the passband. The stopband has always 0dB.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(double centerFrequency, double widthFrequency, double gainDb, double stopBandDb) {
        band_shelf_base::setup(FilterOrder, centerFrequency, widthFrequency, gainDb, stopBandDb);
    }

    ///
    /// Calculates the coefficients of the filter
    /// @param reqOrder Requested order which can be less than the instantiated one
    /// @param centerFrequency Normalised centre frequency (0..1/2) of the bandpass
    /// @param widthFrequency Width of the bandpass
    /// @param gainDb Gain in the passband. The stopband has always 0dB.
    /// @param stopBandDb Permitted ripples in dB in the stopband
    ///
    void setup_n(
        int reqOrder,
        double centerFrequency,
        double widthFrequency,
        double gainDb,
        double stopBandDb
    ) {
        if (reqOrder > FilterOrder) { throw_invalid_argument(orderTooHigh); }
        band_shelf_base::setup(reqOrder, centerFrequency, widthFrequency, gainDb, stopBandDb);
    }
};

} // namespace ChebyshevII
} // namespace Iir
