// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file particle_filter_2.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <Eigen/Dense>
#include <functional>
#include <vector>

namespace ba7lya::dsp {

struct particle {
    Eigen::VectorXd state; // 状态向量
    double weight;         // 权重
};

class particle_filter {
public:
    // 预测步
    void predict(double delta_time) {
        for (auto& particle : particles) {
            particle.state = state_transition(particle.state, delta_time);
        }
    }

    // 更新步
    void update(const Eigen::VectorXd& observation) {
        double total_weight = 0.0;

        // 更新权重
        for (auto& particle : particles) {
            particle.weight *= observation_likelihood(observation, particle.state);
            total_weight += particle.weight;
        }

        // 归一化权重
        if (total_weight > 0) {
            for (auto& particle : particles) { particle.weight /= total_weight; }
        }

        // 重采样
        resample();
    }

    // 状态估计
    Eigen::VectorXd estimate_state() {
        Eigen::VectorXd mean_state = Eigen::VectorXd::Zero(particles[0].state.size());

        for (const auto& particle : particles) { mean_state += particle.weight * particle.state; }

        return mean_state;
    }

    // 不确定性估计
    Eigen::MatrixXd estimate_covariance() {
        Eigen::VectorXd mean_state = estimate_state();
        Eigen::MatrixXd cov = Eigen::MatrixXd::Zero(mean_state.size(), mean_state.size());

        for (const auto& particle : particles) {
            Eigen::VectorXd diff = particle.state - mean_state;
            cov += particle.weight * diff * diff.transpose();
        }

        return cov;
    }

private:
    vector<particle> particles;
    int n_particles;

    // 状态转移模型
    function<Eigen::VectorXd(const Eigen::VectorXd&, double)> state_transition;

    // 观测模型
    function<double(const Eigen::VectorXd&, const Eigen::VectorXd&)> observation_likelihood;
};

} // namespace ba7lya::dsp
