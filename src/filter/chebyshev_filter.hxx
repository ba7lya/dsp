// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file chebyshev_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-02-27
/// @copyright Copyright (c) 2026
///

#pragma once

#include "filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 切比雪夫滤波器
///
class chebyshev_filter : public filter {
public:
    chebyshev_filter();
    ~chebyshev_filter();

private:
};

chebyshev_filter::chebyshev_filter() {}

chebyshev_filter::~chebyshev_filter() {}

} // namespace ba7lya::dsp
