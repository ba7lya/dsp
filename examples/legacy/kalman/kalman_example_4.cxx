// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file example_3.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief 恒定速度模型示例
/// @version 0.1
/// @date 2025-11-25
/// @copyright Copyright (c) 2025
///

#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

#include "kalman_filter.hxx"

int main() {
    using namespace ba7lya::dsp;

    constexpr int StatDim = 4; // 状态维度: [x, y, vx, vy]
    constexpr int MeasDim = 2; // 观测维度: [x, y]

    kalman_filter<double, StatDim, MeasDim> kf;

    // 初始化状态: [x, y, vx, vy]
    Eigen::Vector4d init_state(0.0, 0.0, 1.0, 0.5);               // 初始位置和速度
    Eigen::Matrix4d init_cov = Eigen::Matrix4d::Identity() * 0.1; // 初始协方差

    kf.init(init_state, init_cov);

    // 设置系统模型
    double dt = 0.1; // 时间步长

    // 状态转移矩阵 (恒定速度模型)
    Eigen::Matrix4d F;
    F << 1, 0, dt, 0, 0, 1, 0, dt, 0, 0, 1, 0, 0, 0, 0, 1;

    // 过程噪声协方差
    Eigen::Matrix4d q = Eigen::Matrix4d::Identity() * 0.01;

    // 观测矩阵 (只能观测位置)
    Eigen::Matrix<double, 2, 4> H;
    H << 1, 0, 0, 0, 0, 1, 0, 0;

    // 观测噪声协方差
    Eigen::Matrix2d R = Eigen::Matrix2d::Identity() * 0.1;

    kf.set_model(F, q, H, R);

    // 生成模拟数据
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> pos_noise(0, 0.1);

    std::vector<Eigen::Vector2d> true_positions;
    std::vector<Eigen::Vector2d> measurements;
    std::vector<Eigen::Vector2d> estimates;

    // 模拟50个时间步
    for (int i = 0; i < 50; ++i) {
        // 真实位置 (恒定速度运动)
        double true_x = i * dt * 1.0;
        double true_y = i * dt * 0.5;
        true_positions.emplace_back(true_x, true_y);

        // 带噪声的观测
        double meas_x = true_x + pos_noise(gen);
        double meas_y = true_y + pos_noise(gen);
        measurements.emplace_back(meas_x, meas_y);

        // 卡尔曼滤波步骤
        kf.predict();
        kf.update(Eigen::Vector2d(meas_x, meas_y));

        Eigen::Vector4d state = kf.get_state();
        estimates.emplace_back(state(0), state(1));
    }

    // 输出结果
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Time\tTrue_X\tTrue_Y\tMeas_X\tMeas_Y\tEst_X\tEst_Y\n";

    for (int i = 0; i < 50; ++i) {
        std::cout << i * dt << "\t"               //
                  << true_positions[i](0) << "\t" //
                  << true_positions[i](1) << "\t" //
                  << measurements[i](0) << "\t"   //
                  << measurements[i](1) << "\t"   //
                  << estimates[i](0) << "\t"      //
                  << estimates[i](1) << "\n";
    }

    // 计算误差统计
    double meas_error = 0.0;
    double est_error = 0.0;

    for (int i = 0; i < 50; ++i) {
        meas_error += (measurements[i] - true_positions[i]).norm();
        est_error += (estimates[i] - true_positions[i]).norm();
    }

    std::cout << "\nPerformance Summary:\n";
    std::cout << "Average Measurement Error: " << meas_error / 50 << "\n";
    std::cout << "Average Estimation Error: " << est_error / 50 << "\n";
    std::cout << "Improvement: " << (meas_error - est_error) / meas_error * 100 << "%\n";

    return 0;
}
