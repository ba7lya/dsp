// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Definitions of Selective Repeat ARQ classes
 * \author Anders Persson and
 * Tony Ottosson
 *
 * -------------------------------------------------------------------------
 *

 * * Copyright (C) 1995-2010  (see AUTHORS file for a list of contributors)
 *
 * This file is part
 * of IT++ - a C++ library of mathematical, signal
 * processing, speech processing, and
 * communications classes and functions.
 *
 * IT++ is free software: you can redistribute it and/or
 * modify it under the
 * terms of the GNU General Public License as published by the Free Software

 * * Foundation, either version 3 of the License, or (at your option) any
 * later version.
 *
 *
 * IT++ is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more
 * details.
 *
 * You should have received a copy of the GNU
 * General Public License along
 * with IT++.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * -------------------------------------------------------------------------
 */

#ifndef SELECTIVE_REPEAT_H
#define SELECTIVE_REPEAT_H

#include <itpp/base/vec.h>

#if (defined(_MSC_VER) && defined(ITPP_SHARED_LIB) \
     && !(defined(itpp_EXPORTS) || defined(itpp_debug_EXPORTS)))

#ifndef ITPP_PROTOCOL_EXCLUDED
#define ITPP_PROTOCOL_EXCLUDED
#pragma message("PROTOCOL definitions are not available for MSVC shared builds")
#endif

#else

#include <itpp/base/array.h>
#include <itpp/protocol/front_drop_queue.h>
#include <itpp/protocol/packet.h>

namespace ba7lya::dsp {

//! \addtogroup protocol
//@{

/*! ADD DOCUMENTATION HERE

 */
class selective_repeat_arq_sender {
public:
    //! ADD DOCUMENTATION HERE
    selective_repeat_arq_sender();

    //! ADD DOCUMENTATION HERE
    selective_repeat_arq_sender(
        const int Seq_no_size,
        const int Buffer_size_factor,
        const int Link_packet_size,
        const Ttype Time_out
    );

    //! ADD DOCUMENTATION HERE
    ~selective_repeat_arq_sender();

    //! ADD DOCUMENTATION HERE
    void set_parameters(
        const int Seq_no_size, // # bits in sequence no.
        const int
            Buffer_size_factor,     // Link-packet buffer size = 2^(Seq_no_size)*Buffer_size_factor.
        const int Link_packet_size, // Size of the link packets in bytes.
        const Ttype Time_out
    ); // Idle time before retransmission.

    // -- Slots -- //
    slot<selective_repeat_arq_sender, packet*> packet_input;     //!< Receives incoming packets.
    slot<selective_repeat_arq_sender, array<packet*>> ack_input; //!< Receives incoming ack/nacks.
    slot<selective_repeat_arq_sender, void*>
        query_nof_ready_packets; //!< Receives incoming query for number of packets ready to
                                 //!< transmit.
    slot<selective_repeat_arq_sender, int>
        packet_output_request; //!< Receives incoming packet output requests.

    // -- Signals -- //
    signal<array<packet*>> packet_output; //!< Delivers transmitted packets.
    signal<int> nof_ready_packets;        //!< Delivers no ready packets.
    signal<int> buffer_overflow;          //!< Signals buffer overflows.

    //! ADD DOCUMENTATION HERE
    int buffer_size();
    //! ADD DOCUMENTATION HERE
    int link_packets_buffered();
    //! ADD DOCUMENTATION HERE
    int nof_ready_link_packets();
    //! ADD DOCUMENTATION HERE
    int link_packets_queued_waiting_for_transmission();
    //! ADD DOCUMENTATION HERE
    Ttype link_packets_max_queuing_time();
    //! ADD DOCUMENTATION HERE
    void get_link_packets(const int K, array<packet*>& pa);

private:
    void handle_ack_input(array<packet*> packet_array); // Take care of incomming ack/nacks.
    void handle_packet_input(packet* P);                // Take care of incomming packets.
    void handle_packet_output_request(int K);           // Take care of incomming packet requests.
    void handle_query_nof_ready_packets(void*); // Take care of incomming query for number of
                                                // packets ready to transmit.
    void retransmit(int Sequence_number
    ); // Take care of incomming query for number of packets ready to transmit.
    void remove(const int Sequence_number);
    void push_packet_on_tx_buffer(packet* packet);
    int buffered_non_outstanding();
    int free_sequence_numbers();
    int sequence_number_2_buffer_index(const int Sequence_number);
    void schedule_output(
        const int Buffer_index,
        const int Sequence_number,
        const bool Retransmission
    );
    void cancel_output(const int Sequence_number);
    void fill_output();
    int feasable_blocks();
    bool parameters_ok;
    front_drop_queue ip_pkt_queue;
    array<link_packet*> input_buffer;
    int input_buffer_size;
    int input_next;
    int input_free_space;
    int seq_no_size;
    int seq_no;
    int seq_no_max;
    int tx_next;
    int tx_last;
    int outstanding;
    int id;
    Ttype time_out;
    array<a_timer<selective_repeat_arq_sender, int>> timer;
    ivec output_indexes;
    ivec retransmission_indexes;
    int rd_pos;
    int rt_pos;
    int scheduled_total;
    int scheduled_retransmissions;
    int no_retransmit;
    int link_packet_size;
};

/*! ADD DOCUMENTATION HERE

 */
class selective_repeat_arq_receiver {
public:
    //! ADD DOCUMENTATION HERE
    selective_repeat_arq_receiver();

    //! ADD DOCUMENTATION HERE
    selective_repeat_arq_receiver(const int Seq_no_size);

    //! ADD DOCUMENTATION HERE
    ~selective_repeat_arq_receiver();

    // -- Slots -- //
    slot<selective_repeat_arq_receiver, array<packet*>>
        packet_input; //!< Receives incoming packets.

    // -- Signals -- //
    signal<array<packet*>> ack_output; //!< Delivers ack.
    signal<packet*> packet_output;     //!< Delivers received packets.

    //! ADD DOCUMENTATION HERE
    void set_parameters(const int Seq_no_size); // # bits in sequence no.

private:
    bool greater_modulo_l(const int a, const int b);
    void handle_packet_input(array<packet*>); // Take care of incomming packets.
    int seq_no_size;
    int seq_no_max;
    array<link_packet*> rx_buffer;
    int Rnext;
    int id;
    bool parameters_ok;
};

//@}

} // namespace ba7lya::dsp

#endif

#endif // #ifndef SELECTIVE_REPEAT_H

