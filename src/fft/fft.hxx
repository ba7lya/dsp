// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file fft.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include <complex>
#include <vector>

void fft(std::vector<std::complex<float>>& Y);
void ifft(std::vector<std::complex<float>>& Y);
