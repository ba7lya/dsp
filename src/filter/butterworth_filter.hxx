// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file butterworth_filter.hxx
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
/// @brief 巴特沃斯滤波器
///
class butterworth_filter : public filter {
public:
    butterworth_filter();
    ~butterworth_filter();

private:
};

butterworth_filter::butterworth_filter() {}

butterworth_filter::~butterworth_filter() {}

} // namespace ba7lya::dsp
