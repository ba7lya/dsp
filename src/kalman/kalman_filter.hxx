// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file kalman_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2025-07-11
/// @copyright Copyright (c) 2025
///

#pragma once

#include <Eigen/Dense>
#include <iostream>

namespace ba7lya::dsp {

/*

///
/// @brief 卡尔曼滤波器
/// @tparam N 状态维度
///
template<size_t N>
class kalman_filter {
public:
    kalman_filter(
        double initial_state,
        double initial_estimate_error,
        double process_noise,
        double measurement_noise
    )
        : state_(initial_state)
        , esti_error_(initial_estimate_error)
        , proc_noise_(process_noise)
        , meas_noise_(measurement_noise) {}

    // 预测步骤
    void predict() { esti_error_ += proc_noise_; }

    // 更新步骤
    void update(double measurement) {
        gain_ = esti_error_ / (esti_error_ + meas_noise_);
        state_ += gain_ * (measurement - state_);
        esti_error_ = (1 - gain_) * esti_error_;
    }

    double get_state() const { return state_; }

private:
    double state_;      // 系统状态
    double esti_error_; // 估计误差协方差
    double proc_noise_; // 过程噪声
    double meas_noise_; // 测量噪声
    double gain_;       // 卡尔曼增益
};

///
/// @brief 卡尔曼滤波器模板类
/// @tparam StatDim
/// @tparam MeasDim
/// @tparam CtrlDim
///
template<int StatDim, int MeasDim, int CtrlDim = 0>
class kalman_filter {
public:
    using StateVector = Eigen::Matrix<double, StatDim, 1>;
    using StateMatrix = Eigen::Matrix<double, StatDim, StatDim>;
    using MeasVector = Eigen::Matrix<double, MeasDim, 1>;
    using MeasMatrix = Eigen::Matrix<double, MeasDim, StatDim>;
    using CtrlVector = Eigen::Matrix<double, CtrlDim, 1>;
    using CtrlMatrix = Eigen::Matrix<double, StatDim, CtrlDim>;
    using GainMatrix = Eigen::Matrix<double, StatDim, MeasDim>;

    kalman_filter() {
        // 初始化矩阵
        x_.setZero();
        P_.setIdentity();
        F_.setIdentity();
        Q_.setIdentity();
        H_.setIdentity();
        R_.setIdentity();
        if constexpr (CtrlDim > 0) { B_.setZero(); }
        initialized_ = false;
    }

    void init(const StateVector& x0, const StateMatrix& P0) {
        x_ = x0;
        P_ = P0;
        initialized_ = true;
    }

    void setStateTransitionMatrix(const StateMatrix& F) { F_ = F; }

    void setProcessNoiseCovariance(const StateMatrix& Q) { Q_ = Q; }

    void setObservationMatrix(const MeasMatrix& H) { H_ = H; }

    void setMeasurementNoiseCovariance(const Eigen::Matrix<double, MeasDim, MeasDim>& R) { R_ = R; }

    void setControlMatrix(const CtrlMatrix& B) { B_ = B; }

    const StateVector& getState() const { return x_; }

    const StateMatrix& getCovariance() const { return P_; }

    bool isInitialized() const { return initialized_; }

    void predict(const CtrlVector& u = CtrlVector()) {
        if (!initialized_) {
            std::cerr << "Filter not initialized!" << std::endl;
            return;
        }

        // 状态预测: x = F*x + B*u
        if constexpr (CtrlDim > 0) {
            if (u.size() == CtrlDim) { x_ = F_ * x_ + B_ * u; }
            else { x_ = F_ * x_; }
        }
        else { x_ = F_ * x_; }

        // 协方差预测: P = F*P*F^T + Q
        P_ = F_ * P_ * F_.transpose() + Q_;
    }

    void update(const MeasVector& z) {
        if (!initialized_) {
            std::cerr << "Filter not initialized!" << std::endl;
            return;
        }

        // 计算卡尔曼增益: K = P*H^T*(H*P*H^T + R)^-1
        Eigen::Matrix<double, MeasDim, MeasDim> S = H_ * P_ * H_.transpose() + R_;
        GainMatrix K = P_ * H_.transpose() * S.inverse();

        // 状态更新: x = x + K*(z - H*x)
        StateVector y = z - H_ * x_;
        x_ = x_ + K * y;

        // 协方差更新: P = (I - K*H)*P
        StateMatrix I = StateMatrix::Identity();
        P_ = (I - K * H_) * P_;
    }

private:
    StateVector x_;                             // 状态向量
    StateMatrix P_;                             // 误差协方差矩阵
    StateMatrix F_;                             // 状态转移矩阵
    StateMatrix Q_;                             // 过程噪声协方差矩阵
    MeasMatrix H_;                              // 观测矩阵
    Eigen::Matrix<double, MeasDim, MeasDim> R_; // 观测噪声协方差矩阵
    CtrlMatrix B_;                              // 控制矩阵
    bool initialized_;
};

*/

///
/// @brief 卡尔曼滤波器模板类
/// @tparam T 数据类型
/// @tparam StatDim 状态维度
/// @tparam MeasDim 观测维度
/// @tparam CtrlDim 控制维度（默认为0）
///
template<typename T, int StatDim, int MeasDim, int CtrlDim = 0>
class kalman_filter {
public:
    kalman_filter() = default;

    /// @brief 初始化滤波器
    /// @param initial_state 初始状态
    /// @param initial_covariance 初始协方差
    void init(
        const Eigen::Matrix<T, StatDim, 1>& initial_state,
        const Eigen::Matrix<T, StatDim, StatDim>& initial_covariance
    );

    /// @brief 设置状态转移模型
    /// @param F 状态转移矩阵
    /// @param Q 过程噪声协方差矩阵
    /// @param H 观测矩阵
    /// @param R 观测噪声协方差矩阵
    void set_model(
        const Eigen::Matrix<T, StatDim, StatDim>& F,
        const Eigen::Matrix<T, StatDim, StatDim>& q,
        const Eigen::Matrix<T, MeasDim, StatDim>& H,
        const Eigen::Matrix<T, MeasDim, MeasDim>& R
    );

    /// @brief 设置控制模型
    /// @param B 控制输入矩阵
    void set_ctrl_model(const Eigen::Matrix<T, StatDim, CtrlDim>& B);

    /// @brief 预测
    void predict();

    /// @brief 带控制输入的预测
    /// @param u 控制输入
    void predict(const Eigen::Matrix<T, CtrlDim, 1>& u);

    /// @brief 更新
    /// @param z 观测值
    void update(const Eigen::Matrix<T, MeasDim, 1>& z);

    /// @brief 获取当前状态估计
    /// @return 当前状态估计
    Eigen::Matrix<T, StatDim, 1> get_state() const { return x_; }

    /// @brief 获取当前协方差估计
    /// @return 当前协方差估计
    Eigen::Matrix<T, StatDim, StatDim> get_covariance() const { return P_; }

private:
    Eigen::Matrix<T, StatDim, 1> x_;       // 状态向量
    Eigen::Matrix<T, StatDim, StatDim> P_; // 状态协方差矩阵
    Eigen::Matrix<T, StatDim, StatDim> F_; // 状态转移矩阵
    Eigen::Matrix<T, StatDim, StatDim> Q_; // 过程噪声协方差矩阵
    Eigen::Matrix<T, MeasDim, StatDim> H_; // 观测矩阵
    Eigen::Matrix<T, MeasDim, MeasDim> R_; // 观测噪声协方差矩阵
    Eigen::Matrix<T, StatDim, CtrlDim> B_; // 控制输入矩阵（可选）
};

// 模板类方法实现

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::init(
    const Eigen::Matrix<T, StatDim, 1>& initial_state,
    const Eigen::Matrix<T, StatDim, StatDim>& initial_covariance
) {
    x_ = initial_state;
    P_ = initial_covariance;
}

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::set_model(
    const Eigen::Matrix<T, StatDim, StatDim>& F,
    const Eigen::Matrix<T, StatDim, StatDim>& q,
    const Eigen::Matrix<T, MeasDim, StatDim>& H,
    const Eigen::Matrix<T, MeasDim, MeasDim>& R
) {
    F_ = F;
    Q_ = q;
    H_ = H;
    R_ = R;
}

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::set_ctrl_model(
    const Eigen::Matrix<T, StatDim, CtrlDim>& B
) {
    B_ = B;
}

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::predict() {
    x_ = F_ * x_;                       // 状态预测: x = F * x
    P_ = F_ * P_ * F_.transpose() + Q_; // 协方差预测: P = F * P * F^T + Q
}

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::predict(const Eigen::Matrix<T, CtrlDim, 1>& u) {
    x_ = F_ * x_ + B_ * u;              // 带控制输入的状态预测: x = F * x + B * u
    P_ = F_ * P_ * F_.transpose() + Q_; // 协方差预测
}

template<typename T, int StatDim, int MeasDim, int CtrlDim>
void kalman_filter<T, StatDim, MeasDim, CtrlDim>::update(const Eigen::Matrix<T, MeasDim, 1>& z) {
    // 计算残差: y = z - H * x
    Eigen::Matrix<T, MeasDim, 1> y = z - H_ * x_;
    // 计算残差协方差: S = H * P * H^T + R
    Eigen::Matrix<T, MeasDim, MeasDim> S = H_ * P_ * H_.transpose() + R_;
    // 计算卡尔曼增益: K = P * H^T * S^-1
    Eigen::Matrix<T, StatDim, MeasDim> K = P_ * H_.transpose() * S.inverse();
    // 状态更新: x = x + K * y
    x_ = x_ + K * y;
    // 协方差更新: P = (I - K * H) * P
    Eigen::Matrix<T, StatDim, StatDim> I = Eigen::Matrix<T, StatDim, StatDim>::Identity();
    P_ = (I - K * H_) * P_;
}

} // namespace ba7lya::dsp
