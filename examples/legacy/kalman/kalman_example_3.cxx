// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file example_5.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief 简单的卡尔曼滤波器演示
/// @version 0.1
/// @date 2025-11-25
/// @copyright Copyright (c) 2025
///

#include <iostream>

#include "kalman_filter.hxx"

int main() {
    using namespace ba7lya::dsp;

    std::cout << "Kalman Filter Library Demo\n";
    std::cout << "===========================\n\n";

    // 一维恒定速度模型
    constexpr int StatDim = 2; // 状态维度: [p, v]
    constexpr int MeasDim = 1; // 观测维度: [p]

    kalman_filter<double, StatDim, MeasDim> kf;

    // 初始化
    Eigen::Vector2d init_state(0.0, 1.0); // 初始位置0，速度1
    Eigen::Matrix2d init_cov;
    init_cov << 1.0, 0.0, 0.0, 1.0;
    kf.init(init_state, init_cov);

    // 设置模型参数
    double dt = 1.0;
    Eigen::Matrix2d F;
    F << 1, dt, 0, 1;
    Eigen::Matrix2d q;
    q << 0.1, 0.0, 0.0, 0.1;
    Eigen::Matrix<double, 1, 2> H;
    H << 1, 0;
    Eigen::Matrix<double, 1, 1> R;
    R << 0.1;
    kf.set_model(F, q, H, R);

    // 模拟几个时间步
    std::cout << "1D Constant Velocity Model:\n";
    std::cout << "Time\tMeasurement\tEstimate\tVelocity\n";

    // 模拟测量值 (真实位置加上噪声)
    std::vector<double> measurements = { 1.1, 2.2, 2.9, 4.1, 4.8 };

    for (int i = 0; i < 5; ++i) {
        kf.predict();
        kf.update(Eigen::Matrix<double, 1, 1>(measurements[i]));

        Eigen::Vector2d state = kf.get_state();
        std::cout << i + 1 << "\t" << measurements[i] << "\t\t" << state(0) << "\t\t" << state(1)
                  << "\n";
    }

    std::cout << "\nDemo completed successfully!\n";
    return 0;
}
