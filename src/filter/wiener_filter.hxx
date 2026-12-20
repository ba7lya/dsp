// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file wiener_filter.hxx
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
/// @brief 威纳滤波器
///
class wiener_filter : public filter {
public:
    wiener_filter();
    ~wiener_filter();

private:
};

wiener_filter::wiener_filter() {}

wiener_filter::~wiener_filter() {}

} // namespace ba7lya::dsp
