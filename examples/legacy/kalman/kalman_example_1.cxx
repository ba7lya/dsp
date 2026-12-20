// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file example_1.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2025-07-11
/// @copyright Copyright (c) 2025
///

#include <iostream>

#include "kalman_filter.hxx"

int main() {
    using namespace ba7lya::dsp;

    // 初始化卡尔曼滤波器
    kalman_filter kf(0.0, 1.0, 0.01, 0.1);

    // 模拟测量数据
    double measurements[] = { 1.1, 1.9, 3.1, 3.9, 5.1 };

    for (auto measurement : measurements) {
        kf.predict();
        kf.update(measurement);
        std::cout << "测量值: " << measurement << ", 估计值: " << kf.get_state() << std::endl;
    }

    return 0;
}
