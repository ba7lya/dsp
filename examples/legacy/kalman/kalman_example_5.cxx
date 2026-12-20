// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file example_4.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief 机器人定位示例
/// @version 0.1
/// @date 2025-11-25
/// @copyright Copyright (c) 2025
///

#include <cmath>
#include <iomanip>
#include <iostream>
#include <random>

#include "kalman_filter.hxx"

namespace Eigen {
using Vector5d = Eigen::Matrix<double, 5, 1>;
using Matrix5d = Eigen::Matrix<double, 5, 5>;
} // namespace Eigen

int main() {
    using namespace ba7lya::dsp;

    constexpr int StatDim = 5; // 状态维度: [x, y, theta, v, omega]
    constexpr int MeasDim = 3; // 观测维度: [x, y, theta](来自GPS和罗盘)
    constexpr int CtrlDim = 2; // 控制维度: [v_cmd, omega_cmd]

    kalman_filter<double, StatDim, MeasDim, CtrlDim> kf;

    // 初始化
    Eigen::Vector5d initial_state(0.0, 0.0, 0.0, 0.0, 0.0);
    Eigen::Matrix5d initial_covariance = Eigen::Matrix5d::Identity() * 0.1;
    kf.init(initial_state, initial_covariance);

    // 设置系统模型参数
    double dt = 0.1;

    Eigen::Matrix5d F = Eigen::Matrix5d::Identity();        // 状态转移矩阵 (非线性模型的线性化近似)
    Eigen::Matrix5d q = Eigen::Matrix5d::Identity() * 0.01; // 过程噪声协方差
    Eigen::Matrix<double, 3, 5> H;                          // 观测矩阵
    H << 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0;
    Eigen::Matrix3d R = Eigen::Matrix3d::Identity() * 0.05; // 观测噪声协方差

    kf.set_model(F, q, H, R);

    // 设置控制输入矩阵
    Eigen::Matrix<double, 5, 2> B;
    B.setZero();
    kf.set_ctrl_model(B);

    // 模拟机器人运动
    std::vector<Eigen::Vector3d> true_poses;
    std::vector<Eigen::Vector3d> measurements;
    std::vector<Eigen::Vector3d> estimates;

    double true_x = 0.0, true_y = 0.0, true_theta = 0.0;
    double v = 1.0;     // 线速度 1 m/s
    double omega = 0.2; // 角速度 0.2 rad/s

    for (int i = 0; i < 100; ++i) {
        // 真实运动模型
        true_x += v * dt * std::cos(true_theta);
        true_y += v * dt * std::sin(true_theta);
        true_theta += omega * dt;

        true_poses.emplace_back(true_x, true_y, true_theta);

        // 模拟传感器测量 (带噪声)
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> noise(0, 0.1);

        Eigen::Vector3d meas;
        meas << true_x + noise(gen), true_y + noise(gen), true_theta + noise(gen) * 0.1;
        measurements.push_back(meas);

        // 卡尔曼滤波
        kf.predict();
        kf.update(meas);

        Eigen::Vector5d state = kf.get_state();
        estimates.emplace_back(state(0), state(1), state(2));
    }

    // 输出结果摘要
    std::cout << "Robot Localization Results:\n";
    std::cout << std::fixed << std::setprecision(3);

    for (int i = 0; i < 10; ++i) { // 只显示前10个时间步
        int idx = i * 10;
        std::cout << "Step " << idx << ":\n";
        std::cout << "  True:     ("            //
                  << true_poses[idx](0) << ", " //
                  << true_poses[idx](1) << ", " //
                  << true_poses[idx](2) << ")\n";
        std::cout << "  Measured: ("              //
                  << measurements[idx](0) << ", " //
                  << measurements[idx](1) << ", " //
                  << measurements[idx](2) << ")\n";
        std::cout << "  Estimated:("           //
                  << estimates[idx](0) << ", " //
                  << estimates[idx](1) << ", " //
                  << estimates[idx](2) << ")\n\n";
    }

    return 0;
}
