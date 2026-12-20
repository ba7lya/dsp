// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file ukf.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-04
/// @copyright Copyright (c) 2026
///

#pragma once

#include "kf.hxx"

namespace ba7lya::dsp {

///
/// @brief Unscented Kalman filter class
///
/// Implements Kalman functions for the discrete system with additive noise
/// \f[ x_k = f(x_{k-1})+Bu_{k-1} + w_{k-1}  \f]
/// and with measurements
/// \f[ z_k = h(x_k) + v_k  \f]
/// where f(x) and h(x) may be nonlinear functions.
///
/// The predict and update stage is using the unscented transform of the sigma
/// points of the input and/or the measurements. <br> For detailed info see:
/// https://users.aalto.fi/~ssarkka/course_k2012/full_course_booklet_2012.pdf
///
class ukf : public kf {
public:
    ukf(uint64_t _N, uint64_t _M, uint64_t _L)
        : kf(_N, _M, _L) {
        alpha = 1e-3;
        beta = 2.0;
        kappa = 0;
        lambda = alpha * alpha * (_N + kappa) - _N;
        X.set_size(_N, 2 * _N + 1);
        X.zeros();
        Wx.set_size(2 * _N + 1);
        Wx.zeros();
        Wp.set_size(2 * _N + 1);
        Wp.zeros();
    }

    void set_alpha(double _a) { alpha = _a; }

    void set_beta(double _b) { beta = _b; }

    void set_kappa(double _k) { kappa = _k; }

    void set_lambda(double _l) { lambda = _l; }

    ///
    /// @brief Calculate sigma point weights
    ///
    void update_weights(void) {
        lambda = alpha * alpha * (N + kappa) - N; // Update lambda

        // Update weights
        Wx(0) = lambda / (N + lambda);
        Wp(0) = lambda / (N + lambda) + (1 - alpha * alpha + beta);

        for (uint64_t n = 1; n <= 2 * N; n++) {
            Wx(n) = 1 / (2 * (N + lambda));
            Wp(n) = Wx(n);
        }
    }

    ///
    /// @brief Calculate sigma points around a reference point
    /// @param _x State matrix
    /// @param _P Covariance matrix
    ///
    void update_sigma(const arma::mat& _x, const arma::mat& _P) {
        // Update sigma points using Cholesky decomposition
        arma::mat _A = sqrt(N + lambda) * arma::chol((_P + _P.t()) / 2, "lower");

        X = arma::repmat(_x, 1, 2 * N + 1);
        X.cols(1, N) += _A;
        X.cols(N + 1, 2 * N) -= _A;
    }

    ///
    /// @brief Calculate unscented transform
    ///
    arma::mat ut(const arma::mat& _x, const arma::mat& _P, const fcn_v _f) {
        uint64_t Ny = static_cast<uint64_t>(_f.size());
        arma::mat y(Ny, 1);
        S.set_size(Ny, Ny);
        C.set_size(N, Ny);

        update_weights();
        update_sigma(_x, _P);

        // Propagate sigma points through nonlinear function
        arma::mat Xy(Ny, 2 * N + 1);
        for (uint64_t n = 0; n < 2 * N + 1; n++) { Xy.col(n) = eval_fcn(_f, X.col(n)); }

        y = Xy * Wx; // New mean

        // New cov
        S = (Xy - arma::repmat(y, 1, 2 * N + 1)) //
          * arma::diagmat(Wp)                    //
          * (Xy - arma::repmat(y, 1, 2 * N + 1)).t();

        // New crosscov
        C = (X - arma::repmat(_x, 1, 2 * N + 1)) //
          * arma::diagmat(Wp)                    //
          * (Xy - arma::repmat(y, 1, 2 * N + 1)).t();

        return y;
    }

    ///
    /// @brief Predict the internal states using a control input.
    /// @param u Input/control signal
    ///
    void predict(const arma::mat u) {
        // Nonlinear process
        if (!lin_proc) {
            x = ut(x, P, f) + B * u; // Do the Unscented Transform
            P = S + q;               // Add process noise cov
        }
        // Linear process
        else {
            x = A * x + B * u;     // Project state
            P = A * P * A.t() + q; // Project error covariance
        }
    }

    ///
    /// @brief Predict the internal states, no control. Convenient function
    ///
    void predict(void) {
        arma::mat u0(L, 1, arma::fill::zeros);
        predict(u0);
    }

    ///
    /// @brief Correct and update the internal states. UKF
    ///
    void update(const arma::mat z) {
        arma::mat z_hat(M, 1);
        // Nonlinear measurement
        if (!lin_meas) {
            z_hat = ut(x, P, h);  // Do the Unscented Transform
            S = S + R;            // Add measurement noise cov
            K = C * arma::inv(S); // Compute the Kalman gain

            // Update estimate with measurement residual
            z_err = z - z_hat;
            x = x + K * z_err;

            // Update covariance
            // TODO: improve numerical perf. Josephs form?
            P = P - K * S * K.t();
        }
        // Linear measurement
        else {
            z_err = z - H * x;                      // Calc residual
            K = P * H.t() * inv(H * P * H.t() + R); // Compute the Kalman gain
            x = x + K * z_err;                      // Update estimate with measurement residual

            // Joseph’s form covariance update
            arma::mat Jf = arma::eye<arma::mat>(N, N) - K * H;
            P = Jf * P * Jf.t() + K * R * K.t();
        }
    }

    ///
    /// @brief Rauch-Tung-Striebel smoother.
    /// See https://users.aalto.fi/~ssarkka/course_k2012/full_course_booklet_2012.pdf
    ///
    void rts_smooth(const arma::mat& Xf, const arma::cube& Pf, arma::mat& Xs, arma::cube& Ps) {
        uint64_t Nf = Xf.n_cols;
        arma::mat X_pred(N, 1, arma::fill::zeros);
        arma::mat P_pred(N, N, arma::fill::zeros);
        arma::mat D_pred(N, N, arma::fill::zeros);

        // Copy forward data
        Xs = Xf;
        Ps = Pf;

        // Backward filter
        for (uint64_t k = Nf - 2; k > 0; k--) {
            if (!lin_proc) {
                // Do the unscented transform
                X_pred = ut(Xf.col(k), Pf.slice(k), f);
                P_pred = S + q;

                // Update
                D_pred = C * inv(P_pred);
                Xs.col(k) += D_pred * (Xs.col(k + 1) - X_pred);
                Ps.slice(k) += D_pred * (Ps.slice(k + 1) - P_pred) * D_pred.t();
            }
            // Linear process
            else {
                X_pred = A * Xf.col(k);               // Project state
                P_pred = A * Pf.slice(k) * A.t() + q; // Project error covariance

                // Update
                D_pred = Pf.slice(k) * A.t() * inv(P_pred);
                Xs.col(k) += D_pred * (Xs.col(k + 1) - X_pred);
                Ps.slice(k) += D_pred * (Ps.slice(k + 1) - P_pred) * D_pred.t();
            }
        }
    }

protected:
    double alpha;  // Spread factor of sigma points
    double beta;   // x distr. prior knowledge factor
    double kappa;  // Scaling par.
    double lambda; //
    arma::mat X;   // Sigma points
    arma::mat S;   // Output covariance
    arma::mat C;   // Cross covariance input-output
    arma::vec Wx;  // Weights states
    arma::vec Wp;  // Weights covariance
};

} // namespace ba7lya::dsp
