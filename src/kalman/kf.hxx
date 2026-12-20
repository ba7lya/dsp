// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file kf.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-15
/// @copyright Copyright (c) 2026
///

#pragma once

#include <functional>

namespace ba7lya::dsp {

#define FCN_XUW \
    [=](arma::mat x, arma::mat u, arma::mat w) // Lambda function f(x,u,w) ([capture] by copy)

using fcn_t = std::function<double(arma::mat, arma::mat, arma::mat)>;
using fcn_v = std::vector<fcn_t>;
using fcn_m = std::vector<fcn_v>;

///
/// @brief Evaluate function f(x,u,w)
/// @param f Function pointer vector
/// @param x Input vector
/// @param u Input vector
/// @param w Input vector
/// @return y Output column vector
///
inline arma::mat eval_fcn(
    const fcn_v f,
    const arma::mat& x,
    const arma::mat& u,
    const arma::mat& w
) {
    arma::mat y((uint64_t)(f.size()), 1, arma::fill::zeros);
    for (uint64_t n = 0; n < y.n_rows; n++) { y(n, 0) = f[n](x, u, w); }
    return y;
}

///
/// @brief Evaluate function f(x,u,w=0)
/// @param f Function pointer vector
/// @param x Input vector
/// @param u Input vector
/// @return y Output column vector
///
inline arma::mat eval_fcn(const fcn_v f, const arma::mat& x, const arma::mat& u) {
    arma::mat w0(0, 0, arma::fill::zeros);
    return eval_fcn(f, x, u, w0);
}

///
/// @brief Evaluate function f(x,u=0,w=0)
/// @param f Function pointer vector
/// @param x Input vector
/// @return y Output column vector
///
inline arma::mat eval_fcn(const fcn_v f, const arma::mat& x) {
    arma::mat w0(0, 0, arma::fill::zeros);
    arma::mat u0(w0);
    return eval_fcn(f, x, u0, w0);
}

///
/// @brief Discretize to a state transition and state noise cov matrix from an LTI system.
///
///  Discretize a continious LTI system using van Loan method. The model is in the form
///     dx/dt = F x + Ww,  w ~ N(0,Qc)
///  Result of discretization is the model
///     x[k] = A x[k-1] + q, q ~ N(0,Q)
///
/// @link http://becs.aalto.fi/en/research/bayes/ekfukf/
/// @param F  LTI system model matrix
/// @param W  LTI system noise model matrix
/// @param Qc LTI power spectra density matrix
/// @param dT Discretization delta time
/// @param A  Output - discrete system model
/// @param Q  Output - discrete state noise cov matrix
///
inline void lti2discr(
    const arma::mat& F,
    const arma::mat& W,
    const arma::mat& Qc,
    const double dT,
    arma::mat& A,
    arma::mat& q
) {
    uint64_t M = F.n_rows;

    // Solve A
    A = arma::expmat(F * dT);

    // Solve Q by using matrix fraction decomposition
    arma::mat AB = arma::zeros(2 * M, M);
    arma::mat CD = arma::zeros(2 * M, 2 * M);
    arma::mat EF = arma::zeros(2 * M, M);
    EF.submat(M, 0, 2 * M - 1, M - 1) = arma::eye(M, M);
    CD.submat(0, 0, M - 1, M - 1) = F;
    CD.submat(M, M, 2 * M - 1, 2 * M - 1) = -F.t();
    CD.submat(0, M, M - 1, 2 * M - 1) = W * Qc * W.t();

    AB = arma::expmat(CD * dT) * EF;

    q = AB.rows(0, M - 1) * arma::inv(AB.rows(M, 2 * M - 1));
}

///
/// @brief Kalman predictor/filter functions.
///
/// @details Implements Kalman functions for the discrete system
/// \f[ x_k = Ax_{k-1}+Bu_{k-1} + w_{k-1}  \f]
/// with measurements
/// \f[ z_k = Hx_k + v_k  \f]
/// The predicting stage is
/// \f[ \hat{x}^-_k = A\hat{x}_{k-1}+Bu_{k-1} \f]
/// \f[ P^-_k = AP_{k-1}A^T+Q \f]
/// and the updates stage
/// \f[ K_k = P^-_kH^T(HP^-_kH^T+R)^{-1} \f]
/// \f[ \hat{x}_k = \hat{x}^-_k + K_k(z_k-H\hat{x}^-_k) \f]
/// \f[ P_k = (I-K_kH)P^-_k \f]
///
/// @link For detailed info see: http://www.cs.unc.edu/~welch/media/pdf/kalman_intro.pdf
///
class kf {
public:
    ///
    /// @brief Constructor.
    ///
    kf(uint64_t _N, uint64_t _M, uint64_t _L) {
        N = _N; // Nr of states
        M = _M; // Nr of measurements/observations
        L = _L; // Nr of inputs
        lin_proc = true;
        lin_meas = true;
        x.set_size(N, 1);
        x.zeros();
        z_err.set_size(M, 1);
        z_err.zeros();
        A.set_size(N, N);
        A.eye();
        B.set_size(N, L);
        B.zeros();
        H.set_size(M, N);
        H.zeros();
        P.set_size(N, N);
        P.eye();
        q.set_size(N, N);
        q.eye();
        R.set_size(M, M);
        R.eye();
        K.set_size(N, M);
        K.zeros();
    }

    ~kf() {}

    ///
    /// @brief Clear the internal states and pointer.
    ///
    void clear() {
        K.zeros();
        P.eye();
        x.zeros();
    }

    void set_state_vec(const arma::mat& _x) { x = _x; } // Set state vector.[Nx1]

    void set_trans_mat(const arma::mat& _A) { A = _A; } // Set state transition matrix.[NxN]

    void set_control_mat(const arma::mat& _B) { B = _B; } // Set input matrix.[NxL]

    void set_meas_mat(const arma::mat& _H) { H = _H; } // Set measurement matrix.[MxN]

    void set_err_cov(const arma::mat& _P) { P = _P; } // Set error covariance matrix.[NxN]

    void set_proc_noise(const arma::mat& _Q) { q = _Q; } // Set process noise cov. matrix.

    void set_meas_noise(const arma::mat& _R) { R = _R; } // Set meas noise cov. matrix.

    void set_kalman_gain(const arma::mat& _K) { K = _K; } // Set Kalman gain matrix.[NxM]

    // Set state transition functions
    void set_trans_fcn(fcn_v _f) {
        f = _f;
        lin_proc = false;
    }

    // Set measurement functions
    void set_meas_fcn(fcn_v _h) {
        h = _h;
        lin_meas = false;
    }

    arma::mat get_state_vec(void) { return x; } // Get states [Nx1]

    arma::mat get_err(void) { return z_err; } // Get pred error [Mx1]

    arma::mat get_kalman_gain(void) { return K; } // Get Kalman gain [NxM]

    arma::mat get_err_cov(void) { return P; } // Get error cov matrix [NxN]

    ///
    /// @brief Predict the internal states using a control input.
    /// @param u Input/control signal
    ///
    void predict(const arma::mat u) {
        x = A * x + B * u;     // New state
        P = A * P * A.t() + q; // New error covariance
    }

    ///
    /// @brief Predict the internal states, no control.
    ///
    void predict() {
        arma::mat u0(L, 1, arma::fill::zeros);
        predict(u0);
    }

    ///
    /// @brief Correct and update the internal states.
    ///
    void update(const arma::mat z) {
        // Compute the Kalman gain
        K = P * H.t() * inv(H * P * H.t() + R);

        // Update estimate with measurement z
        z_err = z - H * x;
        x = x + K * z_err;

        // Joseph’s form covariance update
        arma::mat Jf = arma::eye<arma::mat>(N, N) - K * H;
        P = Jf * P * Jf.t() + K * R * K.t();
    }

    ///
    /// @brief Rauch-Tung-Striebel smoother.
    /// See https://users.aalto.fi/~ssarkka/course_k2012/full_course_booklet_2012.pdf
    ///
    void rts_smooth(const arma::mat& Xf, const arma::cube& Pf, arma::mat& Xs, arma::cube& Ps) {
        uint64_t Nf = Xf.n_cols;
        arma::mat X_pred(N, 1);
        arma::mat P_pred(N, N);
        arma::mat C(N, N);

        // Copy forward data
        Xs = Xf;
        Ps = Pf;

        // Backward filter
        for (uint64_t n = Nf - 2; n > 0; n--) {
            // Project state and error covariance
            X_pred = A * Xf.col(n);
            P_pred = A * Pf.slice(n) * A.t() + q;

            // Update
            C = Pf.slice(n) * A.t() * inv(P_pred);
            Xs.col(n) += C * (Xs.col(n + 1) - X_pred);
            Ps.slice(n) += C * (Ps.slice(n + 1) - P_pred) * C.t();
        }
    }

protected:
    uint64_t N;      // Number of states
    uint64_t M;      // Number of inputs
    uint64_t L;      // Number of measurements/observations
    bool lin_proc;   // Linearity flag for process
    bool lin_meas;   // Linearity flag for measurement
    arma::mat x;     // State vector
    arma::mat z_err; // Prediction error
    arma::mat A;     // State transition matrix
    arma::mat B;     // Input matrix
    arma::mat H;     // Measurement matrix
    arma::mat P;     // Error covariance matrix (estimated accuracy)
    arma::mat q;     // Process noise
    arma::mat R;     // Measurement noise
    arma::mat K;     // Kalman gain vector
    fcn_v f;         // Vector of Kalman state transition functions
    fcn_v h;         // Vector of Kalman measurement functions
};

} // namespace ba7lya::dsp
