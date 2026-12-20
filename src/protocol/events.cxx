// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Implementation of an event-based simulation class
 * \author Anders Persson

 * *
 * -------------------------------------------------------------------------
 *
 * Copyright
 * (C) 1995-2010  (see AUTHORS file for a list of contributors)
 *
 * This file is part of IT++ - a
 * C++ library of mathematical, signal
 * processing, speech processing, and communications classes
 * and functions.
 *
 * IT++ is free software: you can redistribute it and/or modify it under the
 *
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either
 * version 3 of the License, or (at your option) any
 * later version.
 *
 * IT++ is distributed in
 * the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more
 * details.
 *
 * You should have received a copy of the GNU General Public License
 * along
 * with IT++.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * -------------------------------------------------------------------------
 */

#include <itpp/protocol/events.h>

namespace ba7lya::dsp {

Ttype event_queue::t = 0;

unsigned long long int base_event::global_id = 0;

std::priority_queue<
    base_event*,
    std::deque<base_event*, std::allocator<base_event*>>,
    compare_base_event_times>
    event_queue::event_queue;

bool event_queue::keep_running = false;

void event_queue::add(base_event* e) {
    e->expire_t = t + e->delta_t;
    event_queue.push(e);
}

void event_queue::_run() {
    while (!event_queue.empty() && keep_running) {
        base_event* e = event_queue.top(); // Next event to process.
        event_queue.pop();                 // Remove event.

        if (e->active) {     // Only process active events.
            t = e->expire_t; // Update current time.
            e->exec();       // Execute the event.
        }

        delete e; // This event is history!
    }
}

void event_queue::start() {
    keep_running = true;
    _run();
}

void event_queue::stop() { keep_running = false; }

void event_queue::clear() {
    stop();
    base_event* e;

    while (!event_queue.empty()) {
        e = event_queue.top();
        delete e;
        event_queue.pop();
    }

    t = 0;
}

// void Event_Queue::cancel_all(BaseSignal *s){

// }

} // namespace ba7lya::dsp
