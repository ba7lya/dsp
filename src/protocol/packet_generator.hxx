// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Definition of a Packet generator class
 * \author Anders Persson and Tony
 * Ottosson
 *
 * -------------------------------------------------------------------------
 *
 *
 * Copyright (C) 1995-2010  (see AUTHORS file for a list of contributors)
 *
 * This file is part of
 * IT++ - a C++ library of mathematical, signal
 * processing, speech processing, and communications
 * classes and functions.
 *
 * IT++ is free software: you can redistribute it and/or modify it
 * under the
 * terms of the GNU General Public License as published by the Free Software
 *
 * Foundation, either version 3 of the License, or (at your option) any
 * later version.
 *
 * IT++
 * is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General
 * Public License for more
 * details.
 *
 * You should have received a copy of the GNU General
 * Public License along
 * with IT++.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * -------------------------------------------------------------------------
 */

#ifndef PACKET_GENERATOR_H
#define PACKET_GENERATOR_H

#include <itpp/base/random.h>

#if (defined(_MSC_VER) && defined(ITPP_SHARED_LIB) \
     && !(defined(itpp_EXPORTS) || defined(itpp_debug_EXPORTS)))

#ifndef ITPP_PROTOCOL_EXCLUDED
#define ITPP_PROTOCOL_EXCLUDED
#pragma message("PROTOCOL definitions are not available for MSVC shared builds")
#endif

#else

#include <itpp/protocol/packet.h>

namespace ba7lya::dsp {

//! \addtogroup protocol
//@{

/*! ADD DOCUMENTATION HERE

 */
class packet_generator {
public:
    //! ADD DOCUMENTATION HERE
    packet_generator(const int Packet_size = 150, const unsigned long int Max_packets = 0);
    //! ADD DOCUMENTATION HERE
    virtual ~packet_generator();
    //! ADD DOCUMENTATION HERE
    signal<packet*> output;
    //! ADD DOCUMENTATION HERE
    slot<packet_generator, bool> start;
    //! ADD DOCUMENTATION HERE
    void set_parameters(const int Packet_size, const unsigned long int Max_packets);
    //! ADD DOCUMENTATION HERE
    int get_packet_size();
    //! ADD DOCUMENTATION HERE
    int get_max_packets();

protected:
    //! ADD DOCUMENTATION HERE
    virtual Ttype delta_t() = 0;

private:
    slot<packet_generator, packet*> next;
    void handle_next(packet*);
    void handle_start(const bool run);
    bool keep_running;
    unsigned long int id;
    int packet_size;
    unsigned long int max_packets;
};

/*! ADD DOCUMENTATION HERE

 */
class poisson_packet_generator : public packet_generator {
public:
    //! ADD DOCUMENTATION HERE
    poisson_packet_generator(
        const double Avg_bit_rate = 1.0,
        const int Packet_size = 150,
        const unsigned long int Max_packets = 0
    );
    //! ADD DOCUMENTATION HERE
    virtual ~poisson_packet_generator();
    //! ADD DOCUMENTATION HERE
    void set_parameters(
        const double Avg_bit_rate,
        const int Packet_size,
        const unsigned long int Max_packets
    );
    //! ADD DOCUMENTATION HERE
    double get_avg_bit_rate();

protected:
    //! ADD DOCUMENTATION HERE
    virtual Ttype delta_t();
    //! ADD DOCUMENTATION HERE
    double avg_delta_t;
    //! ADD DOCUMENTATION HERE
    double avg_bit_rate;
    //! ADD DOCUMENTATION HERE
    Exponential_RNG ee;
};

/*! ADD DOCUMENTATION HERE

 */
class constant_rate_packet_generator : public poisson_packet_generator {
public:
    //! ADD DOCUMENTATION HERE
    constant_rate_packet_generator(
        const double Avg_bit_rate = 1.0,
        const int Packet_size = 150,
        const unsigned long int Max_packets = 0
    );
    //! ADD DOCUMENTATION HERE
    virtual ~constant_rate_packet_generator();

protected:
    //! ADD DOCUMENTATION HERE
    virtual Ttype delta_t();
};

/*! ADD DOCUMENTATION HERE

 */
class burst_www_packet_generator : public poisson_packet_generator {
public:
    //! ADD DOCUMENTATION HERE
    burst_www_packet_generator(
        const double Avg_bit_rate = 1.0,
        const int Packet_size = 150,
        const int Max_packets = 0
    );
    //! ADD DOCUMENTATION HERE
    virtual ~burst_www_packet_generator();

protected:
    //! ADD DOCUMENTATION HERE
    virtual Ttype delta_t();
    //! ADD DOCUMENTATION HERE
    int N;
    //! ADD DOCUMENTATION HERE
    int Navg;
    //! ADD DOCUMENTATION HERE
    double Ti;
    //! ADD DOCUMENTATION HERE
    double Tr;
};

/*! ADD DOCUMENTATION HERE

 */
class sink {
public:
    //! ADD DOCUMENTATION HERE
    sink(const unsigned long int Max_packets = 1000);
    //! ADD DOCUMENTATION HERE
    ~sink();
    // -- Slots -- //
    //! ADD DOCUMENTATION HERE
    slot<sink, packet*> packet_input;

private:
    void handle_packet_input(packet* packet);
    unsigned long int Ncp;
    unsigned long int Nbytes;
    unsigned long int max_packets;
    Ttype start_time;
};

//@}

} // namespace ba7lya::dsp

#endif

#endif // #ifndef PACKET_GENERATOR_H

