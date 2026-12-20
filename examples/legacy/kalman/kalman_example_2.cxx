// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file kalman_example_n.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2025-10-26
/// @copyright Copyright (c) 2025
///

#include <iostream>

#include "kalman_filter.hxx"

int main() {
    using namespace ba7lya::dsp;

    // 示例：二维位置跟踪（状态：位置和速度）
    constexpr int StateDim = 4; // [x, vx, y, vy]
    constexpr int MeasDim = 2;  // 只能测量位置 [x, y]
    constexpr int CtrlDim = 0;  // 无控制输入

    using Filter = kalman_filter<StateDim, MeasDim, CtrlDim>;
    Filter kf;

    // 初始化状态和协方差
    Filter::StateVector x0;
    x0 << 0.0, 1.0, 0.0, 1.0; // 初始位置(0,0)，速度(1,1)

    Filter::StateMatrix P0 = Filter::StateMatrix::Identity() * 0.1;

    kf.init(x0, P0);

    // 设置状态转移矩阵（匀速运动模型）
    Filter::StateMatrix F;
    F << 1.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0;

    // 设置过程噪声协方差
    Filter::StateMatrix q = Filter::StateMatrix::Identity() * 0.01;

    // 设置观测矩阵（只能观测位置）
    Filter::MeasMatrix H;
    H << 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0;

    // 设置观测噪声协方差
    Eigen::Matrix2d R;
    R << 0.1, 0.0, 0.0, 0.1;

    kf.setStateTransitionMatrix(F);
    kf.setProcessNoiseCovariance(q);
    setObservationMatrix(H);
    setMeasurementNoiseCovariance(R);

    // 模拟测量数据
    std::vector<Filter::MeasVector> measurements
        = { (Filter::MeasVector() << 1.1, 1.2).finished(),
            (Filter::MeasVector() << 2.0, 2.1).finished(),
            (Filter::MeasVector() << 3.2, 3.0).finished(),
            (Filter::MeasVector() << 4.1, 3.9).finished() };

    // 执行卡尔曼滤波
    for (const auto& z : measurements) {
        kf.predict();
        std::cout << "预测后状态: " << kf.get_state().transpose() << std::endl;

        kf.update(z);
        std::cout << "更新后状态: " << kf.get_state().transpose() << std::endl;
        std::cout << "---" << std::endl;
    }

    return 0;
}
