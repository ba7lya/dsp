// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file particle_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#pragma once

#include <algorithm>
#include <cmath>
#include <Eigen/Dense>
#include <functional>
#include <iostream>
#include <memory>
#include <numeric>
#include <random>
#include <type_traits>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 粒子结构体模板
/// @tparam StateType
///
template<typename StateType>
struct particle {
    StateType state; // 粒子状态
    double weight;   // 粒子权重

    particle()
        : weight(1.0) {}

    particle(const StateType& s, double w = 1.0)
        : state(s)
        , weight(w) {}
};

///
/// @brief 重采样策略枚举
///
enum class resampling_strategy {
    SYSTEMATIC,  // 系统重采样
    STRATIFIED,  // 分层重采样
    MULTINOMIAL, // 多项式重采样
    RESIDUAL,    // 残差重采样
    ADAPTIVE     // 自适应重采样
};

///
/// @brief 粒子滤波器模板类
/// @tparam StateType
/// @tparam ObservationType
///
template<typename StateType, typename ObservationType>
class particle_filter {
public:
    // 构造函数
    particle_filter(
        size_t num_particles = 1000,
        resampling_strategy strategy = resampling_strategy::SYSTEMATIC,
        double neff_threshold = 0.5
    )
        : num_particles_(num_particles)
        , neff_threshold_(neff_threshold)
        , resampling_strategy_(strategy)
        , process_noise_(0.1)
        , measurement_noise_(0.1)
        , resampled_last_step_(false)
        , weight_sum_(1.0)
        , effective_sample_size_(num_particles)
        , time_(0.0)
        , delta_time_(1.0) {
        // 初始化随机数生成器
        std::random_device rd;
        rng_.seed(rd());

        // 初始化粒子
        initialize_particles();
    }

    // 虚析构函数
    virtual ~particle_filter() = default;

    // 设置状态转移函数
    void set_state_transition(const StateTransitionFunc& func) { state_transition_ = func; }

    // 设置观测似然函数
    void set_observation_likelihood(const ObservationLikelihoodFunc& func) {
        observation_likelihood_ = func;
    }

    // 设置噪声参数
    void set_noise_parameters(double process_noise, double measurement_noise) {
        process_noise_ = process_noise;
        measurement_noise_ = measurement_noise;
    }

    // 初始化粒子（纯虚函数，由子类实现）
    virtual void initialize_particles() = 0;

    // 预测步骤
    void predict(double control_input = 0.0) {
        if (!state_transition_) { throw std::runtime_error("State transition function not set!"); }

        // 对每个粒子应用状态转移
        for (auto& particle : particles_) {
            particle.state = state_transition_(particle.state, control_input);

            // 添加过程噪声
            add_process_noise(particle.state);
        }

        time_ += delta_time_;
    }

    // 更新步骤
    void update(const ObservationType& observation) {
        if (!observation_likelihood_) {
            throw std::runtime_error("Observation likelihood function not set!");
        }

        // 更新权重
        update_weights(observation);

        // 归一化权重
        normalize_weights();

        // 计算有效粒子数
        calculate_effective_sample_size();

        // 判断是否需要重采样
        if (should_resample()) {
            resample();
            resampled_last_step_ = true;
        }
        else { resampled_last_step_ = false; }
    }

    // 一步预测+更新
    void step(const ObservationType& observation, double control_input = 0.0) {
        predict(control_input);
        update(observation);
    }

    // 获取状态估计
    StateType get_state_estimate() const {
        StateType estimate {};

        if constexpr (is_eigen_type_v<StateType>()) {
            // Eigen类型：加权平均
            estimate = StateType::Zero(particles_[0].state.size());
            for (const auto& particle : particles_) {
                estimate += particle.state * particle.weight;
            }
        }
        else if constexpr (is_arithmetic_type<StateType>()) {
            // 算术类型：加权平均
            estimate = StateType {};
            for (const auto& particle : particles_) {
                estimate += particle.state * particle.weight;
            }
        }
        else {
            // 自定义类型：需要重载operator+和operator*
            estimate = weighted_average();
        }

        return estimate;
    }

    // 获取状态协方差
    template<typename T = StateType>
    auto get_state_covariance() const -> std::enable_if_t<is_eigen_type_v<T>(), Eigen::MatrixXd> {
        Eigen::VectorXd mean = get_state_estimate();
        Eigen::MatrixXd cov = Eigen::MatrixXd::Zero(mean.size(), mean.size());

        for (const auto& particle : particles_) {
            Eigen::VectorXd diff = particle.state - mean;
            cov += particle.weight * (diff * diff.transpose());
        }

        return cov;
    }

    // 获取粒子集合
    const std::vector<particle<StateType>>& get_particles() const { return particles_; }

    // 获取有效粒子数
    double get_effective_sample_size() const { return effective_sample_size_; }

    // 获取权重熵
    double get_weight_entropy() const {
        double entropy = 0.0;
        for (const auto& particle : particles_) {
            if (particle.weight > 0) { entropy -= particle.weight * std::log(particle.weight); }
        }
        return entropy;
    }

    // 重置滤波器
    virtual void reset() {
        initialize_particles();
        time_ = 0.0;
        resampled_last_step_ = false;
    }

    // 保存粒子状态
    void save_state(const std::string& filename) const {
        // 实现粒子状态保存
    }

    // 加载粒子状态
    void load_state(const std::string& filename) {
        // 实现粒子状态加载
    }

protected:
    // 添加过程噪声（虚函数，可被子类重写）
    virtual void add_process_noise(StateType& state) {
        if constexpr (is_arithmetic_type<StateType>()) {
            std::normal_distribution<> dist(0.0, process_noise_);
            state += dist(rng_);
        }
        // 对于其他类型，需要子类实现
    }

    // 更新权重
    void update_weights(const ObservationType& observation) {
        weight_sum_ = 0.0;

        for (auto& particle : particles_) {
            double likelihood = observation_likelihood_(particle.state, observation);

            // 处理数值下溢
            if (likelihood < 1e-100) { likelihood = 1e-100; }

            particle.weight *= likelihood;
            weight_sum_ += particle.weight;
        }
    }

    // 归一化权重
    void normalize_weights() {
        if (weight_sum_ <= 0) {
            // 权重归一化失败，重新均匀分布
            double uniform_weight = 1.0 / num_particles_;
            for (auto& particle : particles_) { particle.weight = uniform_weight; }
            weight_sum_ = 1.0;
        }
        else {
            for (auto& particle : particles_) { particle.weight /= weight_sum_; }
        }
    }

    // 计算有效粒子数
    void calculate_effective_sample_size() {
        double sum_sq_weights = 0.0;
        for (const auto& particle : particles_) {
            sum_sq_weights += particle.weight * particle.weight;
        }

        if (sum_sq_weights > 0) { effective_sample_size_ = 1.0 / sum_sq_weights; }
        else { effective_sample_size_ = 0.0; }
    }

    // 判断是否需要重采样
    bool should_resample() const {
        return (effective_sample_size_ < neff_threshold_ * num_particles_);
    }

    // 重采样
    void resample() {
        switch (resampling_strategy_) {
        case resampling_strategy::SYSTEMATIC:  systematic_resample(); break;
        case resampling_strategy::STRATIFIED:  stratified_resample(); break;
        case resampling_strategy::MULTINOMIAL: multinomial_resample(); break;
        case resampling_strategy::RESIDUAL:    residual_resample(); break;
        case resampling_strategy::ADAPTIVE:    adaptive_resample(); break;
        default:                              systematic_resample();
        }

        // 重采样后权重归一化
        double uniform_weight = 1.0 / num_particles_;
        for (auto& particle : particles_) { particle.weight = uniform_weight; }
        weight_sum_ = 1.0;
    }

    // 系统重采样
    void systematic_resample() {
        std::vector<particle<StateType>> new_particles;
        new_particles.reserve(num_particles_);

        // 构建累积权重
        std::vector<double> cumulative_weights(num_particles_);
        std::partial_sum(
            particles_.begin(),
            particles_.end(),
            cumulative_weights.begin(),
            [](double sum, const particle<StateType>& p) { return sum + p.weight; }
        );

        // 系统重采样
        std::uniform_real_distribution<> dist(0.0, 1.0 / num_particles_);
        double r = dist(rng_);

        size_t i = 0;
        for (size_t m = 0; m < num_particles_; ++m) {
            double U = r + m * (1.0 / num_particles_);

            while (U > cumulative_weights[i] && i < num_particles_ - 1) { ++i; }

            new_particles.push_back(particles_[i]);
        }

        particles_ = std::move(new_particles);
    }

    // 分层重采样
    void stratified_resample() {
        std::vector<particle<StateType>> new_particles;
        new_particles.reserve(num_particles_);

        // 构建累积权重
        std::vector<double> cumulative_weights(num_particles_);
        std::partial_sum(
            particles_.begin(),
            particles_.end(),
            cumulative_weights.begin(),
            [](double sum, const particle<StateType>& p) { return sum + p.weight; }
        );

        for (size_t m = 0; m < num_particles_; ++m) {
            // 每层内均匀采样
            std::uniform_real_distribution<> dist(
                m * (1.0 / num_particles_),
                (m + 1) * (1.0 / num_particles_)
            );
            double U = dist(rng_);

            // 二分查找
            size_t idx = std::lower_bound(cumulative_weights.begin(), cumulative_weights.end(), U)
                       - cumulative_weights.begin();
            idx = std::min(idx, num_particles_ - 1);

            new_particles.push_back(particles_[idx]);
        }

        particles_ = std::move(new_particles);
    }

    // 多项式重采样
    void multinomial_resample() {
        std::vector<particle<StateType>> new_particles;
        new_particles.reserve(num_particles_);

        // 构建累积权重
        std::vector<double> cumulative_weights(num_particles_);
        std::partial_sum(
            particles_.begin(),
            particles_.end(),
            cumulative_weights.begin(),
            [](double sum, const particle<StateType>& p) { return sum + p.weight; }
        );

        std::uniform_real_distribution<> dist(0.0, 1.0);

        for (size_t m = 0; m < num_particles_; ++m) {
            double U = dist(rng_);

            // 二分查找
            size_t idx = std::lower_bound(cumulative_weights.begin(), cumulative_weights.end(), U)
                       - cumulative_weights.begin();
            idx = std::min(idx, num_particles_ - 1);

            new_particles.push_back(particles_[idx]);
        }

        particles_ = std::move(new_particles);
    }

    // 残差重采样
    void residual_resample() {
        std::vector<particle<StateType>> new_particles;

        // 确定性部分
        for (size_t i = 0; i < num_particles_; ++i) {
            int n = static_cast<int>(particles_[i].weight * num_particles_);
            for (int j = 0; j < n; ++j) { new_particles.push_back(particles_[i]); }
        }

        // 随机部分
        size_t M_r = num_particles_ - new_particles.size();
        if (M_r > 0) {
            // 计算残差权重
            std::vector<double> residual_weights(num_particles_);
            for (size_t i = 0; i < num_particles_; ++i) {
                residual_weights[i] = particles_[i].weight * num_particles_
                                    - static_cast<int>(particles_[i].weight * num_particles_);
            }

            // 归一化残差权重
            double sum_residual
                = std::accumulate(residual_weights.begin(), residual_weights.end(), 0.0);
            if (sum_residual > 0) {
                for (auto& w : residual_weights) { w /= sum_residual; }
            }

            // 多项式重采样剩余部分
            std::vector<double> cum_residual(num_particles_);
            std::partial_sum(
                residual_weights.begin(),
                residual_weights.end(),
                cum_residual.begin()
            );

            std::uniform_real_distribution<> dist(0.0, 1.0);
            for (size_t m = 0; m < M_r; ++m) {
                double U = dist(rng_);
                size_t idx = std::lower_bound(cum_residual.begin(), cum_residual.end(), U)
                           - cum_residual.begin();
                idx = std::min(idx, num_particles_ - 1);
                new_particles.push_back(particles_[idx]);
            }
        }

        particles_ = std::move(new_particles);
    }

    // 自适应重采样
    void adaptive_resample() {
        // 根据有效粒子数选择重采样策略
        double ratio = effective_sample_size_ / num_particles_;

        if (ratio < 0.3) { systematic_resample(); }
        else if (ratio < 0.7) { stratified_resample(); }
        else {
            // 不重采样，但添加少量噪声防止退化
            add_regularization_noise();
        }
    }

    // 添加正则化噪声
    virtual void add_regularization_noise() {
        std::normal_distribution<> dist(0.0, process_noise_ * 0.1);
        for (auto& particle : particles_) {
            if constexpr (is_arithmetic_type<StateType>()) { particle.state += dist(rng_); }
        }
    }

    // 加权平均（用于自定义类型）
    virtual StateType weighted_average() const {
        // 默认实现，需要StateType支持+和*运算
        StateType sum {};
        for (const auto& particle : particles_) { sum = sum + particle.state * particle.weight; }
        return sum;
    }

protected:
    // 粒子集合
    std::vector<particle<StateType>> particles_;

    // 粒子数量
    size_t num_particles_;

    // 有效粒子数阈值
    double neff_threshold_;

    // 重采样策略
    resampling_strategy resampling_strategy_;

    // 随机数生成器
    std::mt19937 rng_;

    // 系统模型函数类型
    using StateTransitionFunc = std::function<StateType(const StateType&, double)>;

    // 观测模型函数类型
    using ObservationLikelihoodFunc
        = std::function<double(const StateType&, const ObservationType&)>;

    // 状态转移函数
    StateTransitionFunc state_transition_;

    // 观测似然函数
    ObservationLikelihoodFunc observation_likelihood_;

    // 系统噪声
    double process_noise_;
    double measurement_noise_;

    // 重采样标志
    bool resampled_last_step_;

    // 权重总和
    double weight_sum_;

    // 有效粒子数
    double effective_sample_size_;

    // 时间
    double time_;
    double delta_time_;

private:
    // 类型特性检查
    template<typename T>
    struct is_eigen_type : std::false_type {};

    template<int Rows, int Cols, int Options, int MaxRows, int MaxCols>
    struct is_eigen_type<Eigen::Matrix<double, Rows, Cols, Options, MaxRows, MaxCols>>
        : std::true_type {};

    template<typename T>
    static constexpr bool is_eigen_type_v() {
        return is_eigen_type<T>::value;
    }

    template<typename T>
    static constexpr bool is_arithmetic_type() {
        return std::is_arithmetic<T>::value;
    }
};

// 辅助函数：生成高斯分布粒子
template<typename T>
std::vector<T> generate_gaussian_particles(
    size_t num_particles,
    const T& mean,
    const T& stddev,
    std::mt19937& rng
) {
    std::vector<T> particles;
    particles.reserve(num_particles);

    std::normal_distribution<typename T::Scalar> dist(0.0, 1.0);

    for (size_t i = 0; i < num_particles; ++i) {
        T particle = mean;
        for (int j = 0; j < mean.size(); ++j) { particle(j) += stddev(j) * dist(rng); }
        particles.push_back(particle);
    }

    return particles;
}

} // namespace ba7lya::dsp
