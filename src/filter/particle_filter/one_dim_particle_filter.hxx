// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file one_dim_particle_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#pragma once

#include "particle_filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 示例：一维非线性系统粒子滤波
///
class one_dim_particle_filter : public particle_filter<double, double> {
public:
    one_dim_particle_filter(
        size_t num_particles = 1000,
        double initial_mean = 0.0,
        double initial_std = 1.0
    )
        : particle_filter(num_particles)
        , initial_mean_(initial_mean)
        , initial_std_(initial_std) {
        // 设置状态转移函数（非线性）
        set_state_transition(
            [](double state, double control) -> double
            {
                // 非线性状态转移：x = 0.5*x + 25*x/(1+x^2) + 8*cos(1.2*t) + noise
                static int t = 0;
                t++;
                return 0.5 * state + 25.0 * state / (1 + state * state) + 8.0 * std::cos(1.2 * t)
                     + control;
            }
        );

        // 设置观测似然函数
        set_observation_likelihood(
            [](double state, double observation) -> double
            {
                // 观测模型：z = x^2/20 + noise
                double expected_observation = state * state / 20.0;
                double residual = observation - expected_observation;
                double likelihood = std::exp(-0.5 * residual * residual / (0.1 * 0.1));
                return likelihood;
            }
        );

        set_noise_parameters(0.1, 0.1);
        initialize_particles();
    }

    void initialize_particles() override {
        particles_.clear();
        particles_.reserve(num_particles_);

        std::normal_distribution<> dist(initial_mean_, initial_std_);

        double uniform_weight = 1.0 / num_particles_;
        for (size_t i = 0; i < num_particles_; ++i) {
            double state = dist(rng_);
            particles_.emplace_back(state, uniform_weight);
        }

        weight_sum_ = 1.0;
        effective_sample_size_ = num_particles_;
    }

protected:
    void add_process_noise(double& state) override {
        std::normal_distribution<> dist(0.0, process_noise_);
        state += dist(rng_);
    }

private:
    double initial_mean_;
    double initial_std_;
};

} // namespace ba7lya::dsp
