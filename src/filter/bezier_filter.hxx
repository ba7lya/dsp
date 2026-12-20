// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file bezier_filter.hxx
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
/// @brief 贝塞尔滤波器
///
class bezier_filter : public filter {
public:
    bezier_filter(/* args */);
    ~bezier_filter();

private:
    /* data */
};

bezier_filter::bezier_filter(/* args */) {}

bezier_filter::~bezier_filter() {}

} // namespace ba7lya::dsp
