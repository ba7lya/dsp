// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file timer.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#include "timer.hxx"

#include <cmath>
#include <cstdio>
#include <ctime>
#include <iostream>

namespace ba7lya::dsp {

int gettimeofday(struct timeval* p, void*) {
    union {
        long long ns100; /* time since 1 Jan 1601 in 100ns units */
        FILETIME ft;
    } _now;

    GetSystemTimeAsFileTime(&(_now.ft));
    p->tv_usec = (long)((_now.ns100 / 10LL) % 1000000LL);
    /* time since 1 Jan 1970 */
    p->tv_sec = (long)((_now.ns100 - 116444736000000000LL) / 10000000LL);
    return 0;
}

//! Global object for tic and toc functions
real_timer __tic_toc_timer;

timer::timer() { reset(); }

void timer::start(void) {
    if (!running) {
        start_time = get_current_time();
        running = true;
    }
}

double timer::stop(void) {
    if (running) {
        stop_time = get_current_time();
        elapsed_time += stop_time - start_time;
        running = false;
    }

    return elapsed_time;
}

void timer::reset(double t) {
    elapsed_time = t;
    start_time = 0;
    stop_time = 0;
    running = false;
}

double timer::get_time() const {
    return running ? elapsed_time + get_current_time() - start_time : elapsed_time;
}

void timer::tic(void) {
    reset();
    start();
}

double timer::toc(void) { return get_time(); }

void timer::toc_print(void) {
    std::cout << "Elapsed time = " << get_time() << " seconds" << std::endl;
}

double cpu_timer::get_current_time() const { return static_cast<double>(clock()) / CLOCKS_PER_SEC; }

double real_timer::get_current_time() const {
    struct timeval t;
    gettimeofday(&t, 0);
    return t.tv_sec + t.tv_usec * 1.0e-6;
}

void tic() { __tic_toc_timer.tic(); }

double toc() { return __tic_toc_timer.toc(); }

void toc_print() { __tic_toc_timer.toc_print(); }

void pause(double t) {
    if (t == -1) {
        std::cout << "(Press enter to continue)" << std::endl;
        getchar();
    }
    else {
        real_timer T;
        T.start();
        while (T.get_time() < t);
    }
}

} // namespace ba7lya::dsp
