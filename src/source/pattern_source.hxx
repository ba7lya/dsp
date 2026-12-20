// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file pattern_source.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

#include <vector>

namespace ba7lya::dsp {

///
/// @brief Pattern source
///
class pattern_source {
public:
    //! Constructor. Set pattern and start position
    pattern_source(const vec& pattern, int start_pos = 0);

    //! Destructor
    virtual ~pattern_source() {}

    //! Return a single sample
    double operator()() { return sample(); }

    //! Get a sample vector.
    vec operator()(int n);

    //! Get a sample matrix.
    mat operator()(int h, int w);

private:
    double sample();
    int pos;
    vec pat;
    double mean, var;
};

} // namespace ba7lya::dsp
