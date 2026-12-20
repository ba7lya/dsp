// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file timing.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief A delay class.
/// @note Implements different timing related functions such as delay.
/// @tparam T
///
template<class T>
class delay {
public:
    delay() {
        cur_p = 0;
        D = 0;
    }

    /// @brief Constructor.
    /// @param _D delay
    delay(const arma::uword _D) {
        set_delay(_D);
        clear();
    }

    ~delay() {}

    /// @brief Clears internal state.
    void clear() {
        buf.zeros();
        cur_p = 0;
    }

    void set_delay(const arma::uword _D) {
        D = _D + 1;
        buf.set_size(D);
    }

    /// @brief A delay operator.
    /// @param in sample input
    /// @return
    T operator()(const T& in) {
        buf[cur_p] = in; // Insert new sample
        // Move insertion point
        if (cur_p == 0) { cur_p = D - 1; }
        else { cur_p--; }

        return buf[cur_p];
    }

    /// @brief A delay operator (vector version).
    /// @param in sample input
    /// @return
    arma::Col<T> delay(const arma::Col<T>& in) {
        arma::uword sz = in.size();
        arma::Col<T> out(sz);
        for (arma::uword n = 0; n < sz; n++) { out[n] = this->operator()(in[n]); }
        return out;
    }

private:
    arma::uword D;     // the delay value
    arma::uword cur_p; // pointer to current sample in buffer
    arma::Col<T> buf;  // signal buffer
};

} // namespace ba7lya::dsp
