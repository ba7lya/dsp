///
/// @file pf_demo.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#include <iomanip>
#include <iostream>

#include "particle_filter.hxx"

void testOneDimPF() {
    std::cout << "=== 一维非线性系统粒子滤波测试 ===" << std::endl;

    OneDimParticleFilter pf(1000, 0.0, 5.0);

    // 模拟真实状态和观测
    double true_state = 0.0;
    std::mt19937 rng(42);
    std::normal_distribution<> process_noise(0.0, 0.1);
    std::normal_distribution<> meas_noise(0.0, 0.5);

    for (int step = 0; step < 50; ++step) {
        // 真实状态转移
        true_state = 0.5 * true_state + 25.0 * true_state / (1 + true_state * true_state)
                   + 8.0 * std::cos(1.2 * step) + process_noise(rng);

        // 生成观测
        double observation = true_state * true_state / 20.0 + meas_noise(rng);

        // 粒子滤波步骤
        pf.step(observation);

        // 获取估计
        double estimated_state = pf.getStateEstimate();
        double effective_samples = pf.getEffectiveSampleSize();

        std::cout << "Step " << std::setw(2) << step << ": "
                  << "True=" << std::setw(8) << std::fixed << std::setprecision(3) << true_state
                  << ", Est=" << std::setw(8) << estimated_state << ", Error=" << std::setw(8)
                  << std::abs(true_state - estimated_state) << ", Neff=" << std::setw(6)
                  << std::setprecision(0) << effective_samples << std::endl;
    }
}

void testRobotLocalization() {
    std::cout << "\n=== 机器人定位粒子滤波测试 ===" << std::endl;

    // 地标位置
    std::vector<std::pair<double, double>> landmarks = {
        { 5.0,  5.0  },
        { 5.0,  -5.0 },
        { -5.0, 5.0  },
        { -5.0, -5.0 }
    };

    RobotLocalizationPF pf(2000, landmarks);

    // 模拟机器人运动
    RobotState true_state { 0.0, 0.0, 0.0, 1.0, 0.1 };
    std::mt19937 rng(42);
    std::normal_distribution<> range_noise(0.0, 0.2);
    std::normal_distribution<> bearing_noise(0.0, 0.05);

    for (int step = 0; step < 20; ++step) {
        // 机器人运动
        true_state.theta += true_state.w * 0.1;
        true_state.theta = RobotLocalizationPF::normalizeAngle(true_state.theta);
        true_state.x += true_state.v * 0.1 * std::cos(true_state.theta);
        true_state.y += true_state.v * 0.1 * std::sin(true_state.theta);

        // 生成观测（到最近地标的距离和角度）
        Observation obs;
        double min_distance = std::numeric_limits<double>::max();

        for (const auto& landmark : landmarks) {
            double dx = landmark.first - true_state.x;
            double dy = landmark.second - true_state.y;
            double distance = std::sqrt(dx * dx + dy * dy);
            double bearing = std::atan2(dy, dx) - true_state.theta;

            if (distance < min_distance) {
                min_distance = distance;
                obs.range = distance + range_noise(rng);
                obs.bearing = bearing + bearing_noise(rng);
            }
        }

        // 粒子滤波步骤
        pf.move(true_state.v, true_state.w, 0.1);
        pf.update(obs);

        // 获取估计
        RobotState estimated_state = pf.getStateEstimate();
        double pos_error = std::sqrt(
            std::pow(true_state.x - estimated_state.x, 2)
            + std::pow(true_state.y - estimated_state.y, 2)
        );

        std::cout << "Step " << std::setw(2) << step << ": "
                  << "True=(" << std::setw(5) << std::fixed << std::setprecision(1) << true_state.x
                  << "," << std::setw(5) << true_state.y << ")"
                  << ", Est=(" << std::setw(5) << estimated_state.x << "," << std::setw(5)
                  << estimated_state.y << ")"
                  << ", Error=" << std::setw(5) << std::setprecision(2) << pos_error
                  << ", Neff=" << std::setw(6) << std::setprecision(0)
                  << pf.getEffectiveSampleSize() << std::endl;
    }
}

int main() {
    testOneDimPF();
    testRobotLocalization();
    return 0;
}
