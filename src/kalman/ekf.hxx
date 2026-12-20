// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file ekf.hxx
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
///
/// @brief First order Extended Kalman filter class
///
/// Implements Kalman functions for the discrete system with additive noise
/// \f[ x_k = f(x_{k-1})+Bu_{k-1} + w_{k-1}  \f]
/// and with measurements
/// \f[ z_k = h(x_k) + v_k  \f]
/// where f(x) and h(x) may be nonlinear functions.
/// The predicting stage is
/// \f[ \hat{x}^-_k = A\hat{x}_{k-1}+Bu_{k-1} \f]
/// \f[ P^-_k = AP_{k-1}A^T+Q \f]
/// and the updates stage
/// \f[ K_k = P^-_kH^T(HP^-_kH^T+R)^{-1} \f]
/// \f[ \hat{x}_k = \hat{x}^-_k + K_k(z_k-H\hat{x}^-_k) \f]
/// \f[ P_k = (I-K_kH)P^-_k \f]
///
/// Where A and H is the Jacobians of f(x) and h(x) functions.
///
/// For detailed info see: http://www.cs.unc.edu/~welch/media/pdf/kalman_intro.pdf
///
class ekf : public kf {
public:
    ekf(uint64_t _N, uint64_t _M, uint64_t _L)
        : kf(_N, _M, _L) {
        dx = 1e-7; // default diff step size
    }

    void set_diff_step(double _dx) { dx = _dx; } // Set diff step size

    void set_state_jac(fcn_m _f) { f_jac = _f; } // Set EKF state transition jacobian

    void set_meas_jac(fcn_m _h) { h_jac = _h; } // Set EKF measurement transition jacobian

    ///
    /// @brief Calculate and evaluate Jacobian matrix using finite difference approximation.
    /// @param _F Jacobian matrix d/dx evaluated at x
    /// @param _f Function vector [ f0(x,u,w) ...  fN(x,u,w)]
    /// @param _x State vector
    /// @link Alternative: Complex Step Diff:
    /// http://blogs.mathworks.com/cleve/2013/10/14/complex-step-differentiation/
    ///
    void jacobian_diff(arma::mat& _F, fcn_v _f, const arma::mat& _x) {
        uint64_t nC = _F.n_cols;
        uint64_t nR = static_cast<uint64_t>(_f.size());
        arma::mat z0(nC, 1, arma::fill::zeros); // Zero matrix, assume dim u and w <= states

        if (nR == 0 || nR != _F.n_rows) { err_handler("Function list is empty or wrong size"); }

        for (uint64_t c = 0; c < nC; c++) {
            arma::mat xp(_x);
            arma::mat xm(_x);
            xp(c, 0) += dx;
            xm(c, 0) -= dx;

            // Finite diff approx, evaluate at x,u=0,w=0
            for (uint64_t r = 0; r < nR; r++) {
                _F(r, c) = (_f[r](xp, z0, z0) - _f[r](xm, z0, z0)) / (2 * dx);
            }
        }
    }

    ///
    /// @brief Calculate and evaluate Jacobian matrix using finite difference approximation.
    /// @param _F Jacobian matrix d/dx evaluated at x
    /// @param _f Function vector [ f0(x,u,w) ...  fN(x,u,w)]
    ///
    void jacobian_diff(arma::mat& _F, fcn_v _f) {
        jacobian_diff(_F, _f, x); // Use current state from object
    }

    ///
    /// @brief Evaluate Jacobian matrix using analytical jacobian
    /// @param _F Jacobian matrix d/dx evaluated at x
    /// @param _f_m Jacobian function matrix
    /// @param _x State vector
    ///
    void jacobian_analytical(arma::mat& _F, fcn_m _f_m, const arma::mat& _x) {
        uint64_t nC = _F.n_cols;
        uint64_t nR = static_cast<uint64_t>(_f_m.size());

        if (nR == 0 || nR != _F.n_rows) { std::exception("Function list is empty or wrong size"); }

        arma::mat z0(nC, 1, arma::fill::zeros); // Zero matrix, assume dim u and w <= states
        for (uint64_t c = 0; c < nC; c++) {
            for (uint64_t r = 0; r < nR; r++) { _F(r, c) = _f_m[r][c](_x, z0, z0); }
        }
    }

    ///
    /// @brief Evaluate Jacobian matrix using analytical jacobian
    /// @param _F Jacobian matrix d/dx evaluated at x
    /// @param _f_m Jacobian function matrix
    ///
    void jacobian_analytical(arma::mat& _F, fcn_m _f_m) {
        jacobian_analytical(_F, _f_m, x); // Use current state from object
    }

    ///
    /// @brief Predict the internal states using a control input.
    /// @param u Input/control signal
    ///
    void predict(const arma::mat u) {
        if (!lin_proc) {
            // Update A with jacobian approx or analytical if set
            if (f_jac.size() > 0) { jacobian_analytical(A, f_jac); }
            else { jacobian_diff(A, f); }

            x = eval_fcn(f, x, u); // Predict state   x+ = f(x,u,0)
        }
        else { x = A * x + B * u; } // Linear process
        P = A * P * A.t() + q;      // Project error covariance
    }

    ///
    /// @brief Predict the internal states, no control.
    ///
    void predict(void) {
        arma::mat u0(L, 1, arma::fill::zeros);
        predict(u0);
    }

    ///
    /// @brief Correct and update the internal states. EKF
    ///
    void update(const arma::mat z) {
        arma::mat z_hat(M, 1);

        // Nonlinear measurement
        if (!lin_meas) {
            // Update H with jacobian approx or analytical if set
            if (h_jac.size() > 0) { jacobian_analytical(H, h_jac); }
            else { jacobian_diff(H, h); }
            z_hat = eval_fcn(h, x); // Update measurement
        }
        else { z_hat = H * x; } // Linear meas

        z_err = z - z_hat;                      // Calc residual
        K = P * H.t() * inv(H * P * H.t() + R); // Compute the Kalman gain
        x = x + K * z_err;                      // Update estimate with measurement residual

        // Joseph’s form covariance update
        arma::mat Jf = arma::eye<arma::mat>(N, N) - K * H;
        P = Jf * P * Jf.t() + K * R * K.t();
    }

    ///
    /// @brief Rauch-Tung-Striebel smoother.
    /// @link https://users.aalto.fi/~ssarkka/course_k2012/full_course_booklet_2012.pdf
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
            if (!lin_proc) {
                // Update A with jacobian approx or analytical if set
                if (f_jac.size() > 0) { jacobian_analytical(A, f_jac, Xf.col(n)); }
                else { jacobian_diff(A, f, Xf.col(n)); }

                X_pred = eval_fcn(f, Xf.col(n)); // Project state
            }
            // Linear process
            else { X_pred = A * Xf.col(n); }      // Project state
            P_pred = A * Pf.slice(n) * A.t() + q; // Project error covariance

            // Update
            C = Pf.slice(n) * A.t() * inv(P_pred);
            Xs.col(n) += C * (Xs.col(n + 1) - X_pred);
            Ps.slice(n) += C * (Ps.slice(n + 1) - P_pred) * C.t();
        }
    }

protected:
    fcn_m f_jac; // Matrix of Extended Kalman state transition jacobian
    fcn_m h_jac; // Matrix of Extended Kalman measurement transition jacobian
    double dx;   // Finite difference approximation step size
};

} // namespace ba7lya::dsp
