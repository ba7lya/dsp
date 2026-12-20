// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file rbj.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include "biquad.hxx"
#include "common.hxx"
#include "state.hxx"

namespace Iir {

///
/// Filter realizations based on Robert Bristol-Johnson formulae:
///
/// http://www.musicdsp.org/files/Audio-EQ-Cookbook.txt
///
/// These are all 2nd order filters which are tuned with the Q (or Quality factor).
/// The Q factor causes a resonance at the cutoff frequency. The higher the Q factor the higher the
/// responance. If 0.5 < Q < 1/sqrt(2) then there is no resonance peak. Above 1/sqrt(2) the peak
/// becomes more and more pronounced. For bandpass and stopband the Q factor is replaced by the
/// width of the filter. The higher Q the more narrow the bandwidth of the notch or bandpass.
///

#define ONESQRT2 (1 / sqrt(2))

namespace RBJ {

///
/// The base class of all RBJ filters
///
struct IIR_EXPORT rb_jbase : biquad {
public:
    // filter operation
    template<typename Sample>
    inline Sample filter(Sample s) {
        return static_cast<Sample>(state.filter((double)s, *this));
    }

    // resets the delay lines to zero
    void reset() { state.reset(); }

    // gets the delay lines (=state) of the filter
    const direct_form_i& get_state() { return state; }

private:
    direct_form_i state = {};
};

///
/// Lowpass.
///
struct IIR_EXPORT low_pass : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param cutoffFrequency Normalised cutoff frequency
    /// @param q Q factor determines the resonance peak at the cutoff.
    ///
    void setup_n(double cutoffFrequency, double q = ONESQRT2);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param q Q factor determines the resonance peak at the cutoff.
    ///
    void setup(double sampleRate, double cutoffFrequency, double q = ONESQRT2) {
        setup_n(cutoffFrequency / sampleRate, q);
    }
};

///
/// Highpass.
///
struct IIR_EXPORT high_pass : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param cutoffFrequency Normalised cutoff frequency (0..1/2)
    /// @param q Q factor determines the resonance peak at the cutoff.
    ///
    void setup_n(double cutoffFrequency, double q = ONESQRT2);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param q Q factor determines the resonance peak at the cutoff.
    ///
    void setup(double sampleRate, double cutoffFrequency, double q = ONESQRT2) {
        setup_n(cutoffFrequency / sampleRate, q);
    }
};

///
/// Bandpass with constant skirt gain
///
struct IIR_EXPORT band_pass1 : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param centerFrequency Center frequency of the bandpass
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup_n(double centerFrequency, double bandWidth);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup(double sampleRate, double centerFrequency, double bandWidth) {
        setup_n(centerFrequency / sampleRate, bandWidth);
    }
};

///
/// Bandpass with constant 0 dB peak gain
///
struct IIR_EXPORT band_pass2 : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param centerFrequency Normalised centre frequency of the bandpass
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup_n(double centerFrequency, double bandWidth);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandpass
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup(double sampleRate, double centerFrequency, double bandWidth) {
        setup_n(centerFrequency / sampleRate, bandWidth);
    }
};

///
/// Bandstop filter. Warning: the bandwidth might not be accurate for narrow notches.
///
struct IIR_EXPORT band_stop : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param centerFrequency Normalised Centre frequency of the bandstop
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup_n(double centerFrequency, double bandWidth);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the bandstop
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup(double sampleRate, double centerFrequency, double bandWidth) {
        setup_n(centerFrequency / sampleRate, bandWidth);
    }
};

///
/// Bandstop with Q factor: the higher the Q factor the more narrow is the notch.
/// However, a narrow notch has a long impulse response ( = ringing) and numerical problems might
/// prevent perfect damping. Practical values of the Q factor are about Q = 10 to 20. In terms of
/// the design the Q factor defines the radius of the poles as r = exp(-
/// pi*(centerFrequency/sampleRate)/q_factor) whereas the angles of the poles/zeros define the
/// bandstop frequency. The higher Q the closer r moves towards the unit circle.
///
struct IIR_EXPORT iir_notch : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param centerFrequency Normalised centre frequency of the notch
    /// @param q_factor Q factor of the notch (1 to ~20)
    ///
    void setup_n(double centerFrequency, double q_factor = 10);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param centerFrequency Center frequency of the notch
    /// @param q_factor Q factor of the notch (1 to ~20)
    ///
    void setup(double sampleRate, double centerFrequency, double q_factor = 10) {
        setup_n(centerFrequency / sampleRate, q_factor);
    }
};

///
/// Low shelf: 0db in the stopband and gainDb in the passband.
///
struct IIR_EXPORT low_shelf : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param cutoffFrequency Normalised cutoff frequency
    /// @param gainDb Gain in the passband
    /// @param shelfSlope Slope between stop/passband. 1 = as steep as it can.
    ///
    void setup_n(double cutoffFrequency, double gainDb, double shelfSlope = 1);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param gainDb Gain in the passband
    /// @param shelfSlope Slope between stop/passband. 1 = as steep as it can.
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double shelfSlope = 1) {
        setup_n(cutoffFrequency / sampleRate, gainDb, shelfSlope);
    }
};

///
/// High shelf: 0db in the stopband and gainDb in the passband.
///
struct IIR_EXPORT high_shelf : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param cutoffFrequency Normalised cutoff frequency
    /// @param gainDb Gain in the passband
    /// @param shelfSlope Slope between stop/passband. 1 = as steep as it can.
    ///
    void setup_n(double cutoffFrequency, double gainDb, double shelfSlope = 1);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param cutoffFrequency Cutoff frequency
    /// @param gainDb Gain in the passband
    /// @param shelfSlope Slope between stop/passband. 1 = as steep as it can.
    ///
    void setup(double sampleRate, double cutoffFrequency, double gainDb, double shelfSlope = 1) {
        setup_n(cutoffFrequency / sampleRate, gainDb, shelfSlope);
    }
};

///
/// Band shelf: 0db in the stopband and gainDb in the passband.
///
struct IIR_EXPORT band_shelf : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param centerFrequency Normalised centre frequency
    /// @param gainDb Gain in the passband
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup_n(double centerFrequency, double gainDb, double bandWidth);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param centerFrequency frequency
    /// @param gainDb Gain in the passband
    /// @param bandWidth Bandwidth in octaves
    ///
    void setup(double sampleRate, double centerFrequency, double gainDb, double bandWidth) {
        setup_n(centerFrequency / sampleRate, gainDb, bandWidth);
    }
};

///
/// Allpass filter
///
struct IIR_EXPORT all_pass : rb_jbase {
    ///
    /// Calculates the coefficients
    /// @param phaseFrequency Normalised frequency where the phase flips
    /// @param q Q-factor
    ///
    void setup_n(double phaseFrequency, double q = ONESQRT2);

    ///
    /// Calculates the coefficients
    /// @param sampleRate Sampling rate
    /// @param phaseFrequency Frequency where the phase flips
    /// @param q Q-factor
    ///
    void setup(double sampleRate, double phaseFrequency, double q = ONESQRT2) {
        setup_n(phaseFrequency / sampleRate, q);
    }
};

} // namespace RBJ
} // namespace Iir
