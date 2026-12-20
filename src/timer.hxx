// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file timing2.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief A virtual base class for timers.
///
class timer {
public:
    timer();

    virtual ~timer() {}

    // Start the timer. This does not set the time to zero.
    void start(void);
    // Stop the timer. Returns the elapsed time in seconds.
    double stop(void);
    // Sets the time to time t, which is zero by default. Stops the timer if it is running.
    void reset(double t = 0.0);
    // Resets the timer and starts it.
    void tic(void);
    // Returns the elapsed time since last tic()
    double toc(void);
    // Prints the elapsed time since last tic()
    void toc_print(void);
    // Returns the elapsed time.
    double get_time() const;

protected:
    // Vitrual function that returns teh current time
    virtual double get_current_time() const = 0;
    // The start time of the timer
    double start_time;
    // The stop time of the timer
    double stop_time;
    // The ellapsed time from start to stop
    double elapsed_time;
    // A bool that indicates if the timer is running or not
    bool running;
};

///
/// @brief A CPU time timer
/// @note It is possible to get elapsed time without stopping the timer.
/// Observe that it is also possible to use the macros "time.tic();"
/// to reset and start clock and "time.toc();" stop and print the elapsed time.
/// @warning May give an negative answer if the measured time is too long.
///
class cpu_timer : public timer {
public:
    // Create a new timer. Sets the time to zero.
    cpu_timer() {}

protected:
    double get_current_time() const;
};

///
/// @brief A real time timer
/// @note Measures real time.
/// @note It is possible to get elapsed time without stopping the timer. Observe that it is also
/// possible to use the macros "time.tic();" to reset and start clock and "time.toc_print();" to
/// print the elapsed time.
/// @warning May give an negative answer if the measured time is too long.
///
class real_timer : public timer {
public:
    // Create a new timer. Sets the time to zero.
    real_timer() {}

protected:
    double get_current_time() const;
};

/// @brief Reset and start timer
void tic();

/// @brief Returns the elapsed time since last tic()
/// @return
double toc();

/// @brief Prints the elapsed time since last tic()
void toc_print();

/// @brief pause
/// @param t Pauses for n seconds before continuing or until a key is pressed
void pause(double t = -1);

} // namespace ba7lya::dsp
