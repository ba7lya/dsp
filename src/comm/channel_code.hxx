// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/// 
/// @file channel_code.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Channel Code class virtual interface
/// @version 0.1
/// @date 2026-06-09
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/vec.h>
#include <itpp/comm/modulator.h>
#include <itpp/itexports.h>

namespace ba7lya::dsp {

//---------------------- BCH --------------------------------------

/*!
  \ingroup fec
  \brief Generic Channel Code class

*/
class ITPP_EXPORT channel_code {
public:
    //! Default constructor
    channel_code() {}

    //! Destructor
    virtual ~channel_code() {}

    //! Encode a bvec of input
    virtual void encode(const bvec& uncoded_bits, bvec& coded_bits) = 0;
    //! Encode a bvec of input
    virtual bvec encode(const bvec& uncoded_bits) = 0;

    //! Decode a bvec of coded data.
    virtual void decode(const bvec& codedbits, bvec& decoded_bits) = 0;
    //! Decode a bvec of coded data
    // virtual bvec decode(const bvec &coded_bits);
    virtual bvec decode(const bvec& coded_bits) = 0;

    //! Decode a vec of received data.
    virtual void decode(const vec& received_signal, bvec& decoded_bits) = 0;
    //! Decode a vec of received data
    // virtual bvec decode(const vec &received_signal);
    virtual bvec decode(const vec& received_signal) = 0;

    //! Get the code rate
    virtual double get_rate() const = 0;
};

/*!
  \ingroup fec
  \brief Dummy Channel Code class

  A dummy code class. Uncoded output.
*/
class ITPP_EXPORT dummy_code : public channel_code {
public:
    //! Default constructor
    dummy_code() {}

    //! Destructor
    virtual ~dummy_code() {}

    //! Encode a bvec of input
    virtual void encode(const bvec& uncoded_bits, bvec& coded_bits) { coded_bits = uncoded_bits; }

    //! Encode a bvec of input
    virtual bvec encode(const bvec& uncoded_bits) { return uncoded_bits; }

    //! Decode a bvec of coded data.
    virtual void decode(const bvec& coded_bits, bvec& decoded_bits) { decoded_bits = coded_bits; }

    //! Decode a bvec of coded data.
    virtual bvec decode(const bvec& coded_bits) { return coded_bits; }

    //! Decode a vec of received data. Assumes soft input (BPSK modulated)
    virtual void decode(const vec& received_signal, bvec& decoded_bits) {
        bpsk bpsk;
        bpsk.demodulate_bits(received_signal, decoded_bits);
    }

    //! Decode a vec of received data. Assumes soft input (BPSK modulated)
    virtual bvec decode(const vec& received_signal) {
        bvec out;
        decode(received_signal, out);
        return out;
    }

    //! Get the code rate
    virtual double get_rate() const { return 1.0; }
};

} // namespace ba7lya::dsp

#endif // #ifndef CHANNEL_CODE_H
