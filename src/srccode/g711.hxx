// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file g711.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Implementation of G.711 logarithmic codecs
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/ittypes.h>
#include <utility>

// /*!
//  * \addtogroup audio
//  *
//  * \section g711 G.711 audio codecs
//  * ITU-T G.711 defines two
//  * logarithmic codecs used for PCM audio data. Both codecs are widely used
//  * for 64 kbps serial
//  * transmission in telephone networks.
//  *
//  * Codec algorithms are based on the perceptual properties
//  * of the human ear - weak signals are masked
//  * by strong ones, so only the MSBs of the original
//  * sample can be kept without significant loss of quality.
//  *
//  * u-law compression encodes 14-bit
//  * input sample as floating point value with 1 bit of sign,
//  * 3 bits of exponent and 4 bits of
//  * mantissa, representing the MSBs of the magnitude of the
//  * original sample.
//  *
//  * a-law compression generates output in the same format but operates on 13-bit samples,
//  providing
//  *
//  * somewhat higher output dynamic range at the expense of larger quantization error [SPRA634].
//  *
//  *
//  * Codecs differ in particular details of mantissa and exponent encoding (see [G.711] for
//  details).

// * * G.191 specification provides reference implementation and test vectors for G.711 codecs.
// *
// *
// * \section g711_refs G.711 references
// *
// * - [G711] G.711 : Pulse code modulation (PCM) of voice frequencies; ITU-T Recommendation
// (11/1988)
// * - [G191] G.191 : Software tools for speech and audio coding; ITU-T Recommendation (03/2010)
// * - [SPRA634] Mark A. Castellano, Todd Hiers, Rebecca Ma TMS320C6000 u-Law and A-Law Companding
// with
// *     Software or the McBSP. Application report, Texas Instruments, April 2000.
// */

namespace ba7lya::dsp {

// forward declarations to make friends visible
std::pair<int16_t, int16_t> ulaw_range();
uint8_t ulaw_compress(int16_t s);
int16_t ulaw_expand(uint8_t s);
std::pair<int16_t, int16_t> alaw_range();
uint8_t alaw_compress(int16_t s);
int16_t alaw_expand(uint8_t s);

namespace g711_details {

// This makes compression-expansion tables inaccessible in user's code
// while compression-expansion functions are still defined inline. Also, it
// hides property classes from itpp namespace.

// Base properties of G.711 codecs
class g711_base_properties {
protected:
    //! look-up table used in compression functions
    static ITPP_EXPORT uint8_t compression_table[128];
};

// u-law algorithm properties
class mu_law_properties : public g711_base_properties {
    // u-law codec input bitwidth
    static const int input_bitwidth = 14;
    // offset applied to magnitude of the input sample
    static const int16_t magnitude_offset = 33;
    // maximum input value according to G.711
    static const int16_t input_max = 8158;
    // minimum input value according to G.711
    static const int16_t input_min = -8159;
    // table used in u-law expansion
    static ITPP_EXPORT int16_t expansion_table[256];

    friend std::pair<int16_t, int16_t> itpp::ulaw_range();
    friend uint8_t itpp::ulaw_compress(int16_t s);
    friend int16_t itpp::ulaw_expand(uint8_t s);
};

// a-law algorithm properties
class a_law_properties : public g711_base_properties {
    // a-law codec input bitwidth
    static const int input_bitwidth = 13;
    // maximum input value according to G.711
    static const int16_t input_max = 4095;
    // minimum input value according to G.711
    static const int16_t input_min = -4096;
    // table used in u-law expansion
    static ITPP_EXPORT int16_t expansion_table[256];

    friend std::pair<int16_t, int16_t> itpp::alaw_range();
    friend uint8_t itpp::alaw_compress(int16_t s);
    friend int16_t itpp::alaw_expand(uint8_t s);
};

} // namespace g711_details

/// @brief G.711 u-Law compressor input range. Returns (min,max) input values in std::pair.
/// @return
inline std::pair<int16_t, int16_t> ulaw_range() {
    using namespace g711_details;
    return std::make_pair(mu_law_properties::input_min, mu_law_properties::input_max);
}

/// @brief G.711 u-Law compression function. Returns encoded value for sample \a s.
/// @param s
/// @return
inline uint8_t ulaw_compress(int16_t s) {
    using namespace g711_details;
    // Limiting  and shifting. Negative samples are 1's complemented to align dynamic
    // ranges of positive and negative numbers. Compressed negative
    // and positive values of equal magnitude are distinguished by the sign bit.
    // As per G.711 spec, resulting magnitude is shifted before compression.
    uint8_t sign;
    uint16_t shifted_magnitude;
    if (s >= 0) {
        if (s > mu_law_properties::input_max) { s = mu_law_properties::input_max; }
        shifted_magnitude = s + mu_law_properties::magnitude_offset;
        sign = 0xff;
    }
    else {
        if (s < mu_law_properties::input_min) { s = mu_law_properties::input_min; }
        shifted_magnitude = (mu_law_properties::magnitude_offset - 1) - s;
        sign = 0x7f;
    }
    // use compression table to get the segment number. Segment number corresponds
    // to the exponent value stored in compressed sample.
    uint8_t seg_no = mu_law_properties::compression_table[shifted_magnitude >> 6];
    // extract 4 MSBs of magnitude, except leading 1, compose it with segment number
    // and sign, store 1's complement value as compressed sample
    uint8_t ret = (seg_no << 4) | ((shifted_magnitude >> (seg_no + 1)) & 0x0f);
    ret ^= sign; // 1's complement and add sign
    return ret;
}

// /*!
//   \brief G.711 u-Law expansion function. Returns decoded value for previously compressed sample
//   \a s.
//   \ingroup audio Expansion is performed by the table look up.
// */
inline int16_t ulaw_expand(uint8_t s) { return g711_details::mu_law_properties::expansion_table[s]; }

// /*!
//   \brief G.711 a-Law compressor input range. Returns (min,max) input values in std::pair.
//   \ingroup audio
// */
inline std::pair<int16_t, int16_t> alaw_range() {
    using namespace g711_details;
    return std::make_pair(a_law_properties::input_min, a_law_properties::input_max);
}

// /*!
//   \brief G.711 a-Law compression function. Returns encoded value for sample \a s.
//   \ingroup audio
// */
inline uint8_t alaw_compress(int16_t s) {
    using namespace g711_details;
    // Limiting. Negative samples are 1's complemented to align dynamic
    // ranges of positive and negative numbers. Compressed negative
    // and positive values of equal magnitude are distinguished by the sign bit.
    uint8_t sign;
    uint16_t magnitude;
    if (s >= 0) {
        if (s > a_law_properties::input_max) { s = a_law_properties::input_max; }
        magnitude = s;
        sign = 0xd5;
    }
    else { // 1's complement to get magnitude
        if (s < a_law_properties::input_min) { s = a_law_properties::input_min; }
        magnitude = -1 - s;
        sign = 0x55;
    }
    // use compression table to get the exponent.
    uint8_t exp_val = a_law_properties::compression_table[magnitude >> 5];
    uint8_t ret;
    if (exp_val > 0) {
        // extract 4 MSBs of magnitude, except leading 1 and compose it with exponent
        ret = (exp_val << 4) | ((magnitude >> (exp_val)) & 0x0f);
    }
    else { // exp is 0, store 4 MSBs of magnitude
        ret = (uint8_t)magnitude >> 1;
    }
    ret ^= sign; // toggle even bits and add sign
    return ret;
}

// /*!
//   \brief G.711 u-Law expansion function. Returns decoded value for previously compressed sample
//   \a s.
//   \ingroup audio Expansion is performed by the table look up.
// */
inline int16_t alaw_expand(uint8_t s) { return g711_details::a_law_properties::expansion_table[s]; }

} // namespace ba7lya::dsp
