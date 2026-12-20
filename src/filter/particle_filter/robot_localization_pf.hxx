// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file robot_localization_pf.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#pragma once

#include "particle_filter.hxx"

namespace ba7lya::dsp {

// 机器人状态
struct robot_state {
    double x;     // x位置
    double y;     // y位置
    double theta; // 朝向
    double v;     // 速度
    double w;     // 角速度

    // 支持Eigen转换
    Eigen::VectorXd to_vector() const {
        Eigen::VectorXd vec(5);
        vec << x, y, theta, v, w;
        return vec;
    }

    static robot_state from_vector(const Eigen::VectorXd& vec) {
        robot_state state;
        state.x = vec(0);
        state.y = vec(1);
        state.theta = vec(2);
        state.v = vec(3);
        state.w = vec(4);
        return state;
    }

    // 重载运算符
    robot_state operator+(const robot_state& other) const {
        robot_state result;
        result.x = x + other.x;
        result.y = y + other.y;
        result.theta = theta + other.theta;
        result.v = v + other.v;
        result.w = w + other.w;
        return result;
    }

    robot_state operator*(double scalar) const {
        robot_state result;
        result.x = x * scalar;
        result.y = y * scalar;
        result.theta = theta * scalar;
        result.v = v * scalar;
        result.w = w * scalar;
        return result;
    }
};

// 观测：距离和角度
struct observation {
    observation(double r = 0.0, double b = 0.0)
        : range(r)
        , bearing(b) {}

    double range;   // 到地标的距离
    double bearing; // 到地标的角度
};

// 机器人定位粒子滤波
class robot_localization_pf : public particle_filter<robot_state, observation> {
public:
    robot_localization_pf(
        size_t num_particles = 2000,
        const std::vector<std::pair<double, double>>& landmarks = {}
    )
        : particle_filter(num_particles)
        , landmarks_(landmarks) {
        // 设置状态转移函数（机器人运动模型）
        set_state_transition(
            [this](const robot_state& state, double dt) -> robot_state
            {
                robot_state new_state = state;

                // 速度运动模型
                double delta_theta = state.w * dt;
                new_state.theta = normalize_angle(state.theta + delta_theta);

                if (std::abs(state.w) > 1e-6) {
                    // 圆弧运动
                    double turn_radius = state.v / state.w;
                    new_state.x = state.x
                                + turn_radius * (std::sin(new_state.theta) - std::sin(state.theta));
                    new_state.y = state.y
                                + turn_radius * (std::cos(state.theta) - std::cos(new_state.theta));
                }
                else {
                    // 直线运动
                    new_state.x = state.x + state.v * dt * std::cos(state.theta);
                    new_state.y = state.y + state.v * dt * std::sin(state.theta);
                }

                return new_state;
            }
        );

        // 设置观测似然函数
        set_observation_likelihood(
            [this](const robot_state& state, const observation& obs) -> double
            {
                if (landmarks_.empty()) { return 1.0; }

                // 计算到最近地标的距离和角度
                double min_distance = std::numeric_limits<double>::max();
                double min_bearing = 0.0;

                for (const auto& landmark : landmarks_) {
                    double dx = landmark.first - state.x;
                    double dy = landmark.second - state.y;
                    double distance = std::sqrt(dx * dx + dy * dy);
                    double bearing = std::atan2(dy, dx) - state.theta;
                    bearing = normalize_angle(bearing);

                    if (distance < min_distance) {
                        min_distance = distance;
                        min_bearing = bearing;
                    }
                }

                // 计算似然（高斯分布）
                double range_diff = obs.range - min_distance;
                double bearing_diff = obs.bearing - min_bearing;
                bearing_diff = normalize_angle(bearing_diff);

                double range_likelihood = std::exp(
                    -0.5 * range_diff * range_diff / (measurement_noise_ * measurement_noise_)
                );
                double bearing_likelihood = std::exp(
                    -0.5 * bearing_diff * bearing_diff / (measurement_noise_ * measurement_noise_)
                );

                return range_likelihood * bearing_likelihood;
            }
        );

        set_noise_parameters(0.1, 0.2);
        initialize_particles();
    }

    void initialize_particles() override {
        particles_.clear();
        particles_.reserve(num_particles_);

        std::uniform_real_distribution<> x_dist(-10.0, 10.0);
        std::uniform_real_distribution<> y_dist(-10.0, 10.0);
        std::uniform_real_distribution<> theta_dist(-M_PI, M_PI);
        std::uniform_real_distribution<> v_dist(0.0, 2.0);
        std::uniform_real_distribution<> w_dist(-1.0, 1.0);

        double uniform_weight = 1.0 / num_particles_;
        for (size_t i = 0; i < num_particles_; ++i) {
            robot_state state;
            state.x = x_dist(rng_);
            state.y = y_dist(rng_);
            state.theta = theta_dist(rng_);
            state.v = v_dist(rng_);
            state.w = w_dist(rng_);

            particles_.emplace_back(state, uniform_weight);
        }

        weight_sum_ = 1.0;
        effective_sample_size_ = num_particles_;
    }

    // 添加控制输入
    void move(double v, double w, double dt = 0.1) {
        // 预测步骤，使用控制输入
        predict(dt);
    }

protected:
    void add_process_noise(robot_state& state) override {
        std::normal_distribution<> pos_noise(0.0, process_noise_);
        std::normal_distribution<> angle_noise(0.0, process_noise_ * 0.1);
        std::normal_distribution<> vel_noise(0.0, process_noise_ * 0.5);

        state.x += pos_noise(rng_);
        state.y += pos_noise(rng_);
        state.theta = normalize_angle(state.theta + angle_noise(rng_));
        state.v = std::max(0.0, state.v + vel_noise(rng_));
        state.w += vel_noise(rng_) * 0.1;
    }

    // 归一化角度到[-π, π]
    static double normalize_angle(double angle) {
        while (angle > M_PI) { angle -= 2.0 * M_PI; }
        while (angle < -M_PI) { angle += 2.0 * M_PI; }
        return angle;
    }

private:
    // 地标位置
    std::vector<std::pair<double, double>> landmarks_;
};

} // namespace ba7lya::dsp
