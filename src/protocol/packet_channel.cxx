// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Implementation of a Packet channel class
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

#include <itpp/base/math/min_max.h>
#include <itpp/base/random.h>
#include <itpp/base/sort.h>
#include <itpp/protocol/packet_channel.h>

namespace ba7lya::dsp {

packet_channel::packet_channel() {
    parameters_ok = false;
    keep_running = false;
}

packet_channel::packet_channel(
    const double Pr,
    const Ttype Delay,
    const double Block_rate,
    const int Max_slots
) {
    set_parameters(Pr, Delay, Block_rate, Max_slots);
}

packet_channel::~packet_channel() {}

void packet_channel::set_parameters(
    const double Pr,
    const Ttype Delay,
    const double Block_rate,
    const int Max_slots
) {
    it_assert(Delay >= 0, "Packet_Channel::set_parameters(): ");
    it_assert(Pr >= 0.0 && Pr <= 1.0, "Packet_Channel::set_parameters(): ");
    it_assert(Block_rate > 0, "Packet_Channel::set_parameters(): ");
    it_assert(Max_slots >= 0, "Packet_Channel::set_parameters(): ");
    delay = Delay;
    pr = Pr;
    block_time = 1.0 / Block_rate;
    max_slots = Max_slots;
    input.forward(this, &packet_channel::handle_input);
    nof_inputs.forward(this, &packet_channel::handle_nof_inputs);
    start.forward(this, &packet_channel::handle_start);
    keep_running = false;
    explicit_errors = false;
    K = 0;
    k = 0;
    parameters_ok = true;
}

void packet_channel::handle_input(link_packet* M) {
    it_assert(parameters_ok, "Packet_Channel::handle_input(): ");
    it_assert(M != NULL, "Packet_Channel::handle_input(): ");
    if (explicit_errors) {
        if (k < L) {
            lose = lost(k) == K;
            if (lose) { k++; }
        }
        K++;
    }
    else { lose = randu() < pr; }
    if (lose) { delete M; }
    else { output(M, delay); }
    lose = false;
}

void packet_channel::block_rate_loop() {
    it_assert(parameters_ok, "Packet_Channel::block_rate_loop(): ");
    get_nof_inputs(NULL);
    if (keep_running) {
        event_queue::add(
            new event<packet_channel>(this, &packet_channel::block_rate_loop, block_time)
        );
    }
}

void packet_channel::handle_start(const bool run) {
    it_assert(parameters_ok, "Packet_Channel::handle_start(): ");
    if (run && !keep_running) { // Channel is in 'stop' state. Start it and keep running.
        event_queue::add(
            new event<packet_channel>(this, &packet_channel::block_rate_loop, block_time)
        );
    }
    keep_running = run;
}

void packet_channel::handle_nof_inputs(const int Nof_ready_messages) {
    it_assert(Nof_ready_messages >= 0, "Packet_Channel::handle_nof_inputs(): ");
    int L = 0;
    if (max_slots > 0) { L = std::min(Nof_ready_messages, round_i(randu() * max_slots)); }
    else { L = std::min(Nof_ready_messages, 1); }
    if (L > 0) { input_request(L); }
}

void packet_channel::set_errors(const ivec& Lost) {
    L = Lost.length();
    if (L > 0) {
        it_assert(min(Lost) >= 0, "Packet_Channel::set_errors(): ");
        lost = Lost;
        sort(lost);
        explicit_errors = true;
    }
}

// ----------------------------- Ack_Channel --------------------------------

ack_channel::ack_channel() { parameters_ok = false; }

ack_channel::ack_channel(const double Pr, const Ttype Delay) { set_parameters(Pr, Delay); }

ack_channel::~ack_channel() {}

void ack_channel::set_parameters(const double Pr, const Ttype Delay) {
    it_assert(Delay >= 0, "ACK_Channel::set_parameters(): ");
    it_assert(Pr >= 0.0 && Pr <= 1.0, "ACK_Channel::set_parameters(): ");
    delay = Delay;
    pr = Pr;
    input.forward(this, &ack_channel::handle_input);
    explicit_errors = false;
    K = 0;
    k = 0;
    parameters_ok = true;
}

void ack_channel::handle_input(ack* M) {
    it_assert(parameters_ok, "ACK_Channel::handle_input(): ");
    it_assert(M != NULL, "ACK_Channel::handle_input(): ");
    if (explicit_errors) {
        if (k < L) {
            lose = lost(k) == K;
            if (lose) { k++; }
        }
        K++;
    }
    else { lose = randu() < pr; }
    if (lose) { delete M; }
    else { output(M, delay); }
    lose = false;
}

void ack_channel::set_errors(const ivec& Lost) {
    L = Lost.length();
    if (L > 0) {
        it_assert(min(Lost) >= 0, "ACK_Channel::set_errors(): ");
        lost = Lost;
        sort(lost);
        explicit_errors = true;
    }
}

} // namespace ba7lya::dsp
