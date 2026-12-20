// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file mog_diag_em.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief Expectation Maximisation (EM) based optimisers for MOG
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/base_exports.h>
#include <itpp/itexports.h>
#include <itpp/stat/mog_diag.h>

namespace ba7lya::dsp {

///
/// @brief Expectation Maximisation (EM) based optimisers for MOG
///
class mog_diag_em_sup : public mog_diag {
public:
    mog_diag_em_sup() { verbose = false; }

    ~mog_diag_em_sup() {}

    void ml(
        mog_diag& model_in,
        array<vec>& X_in,
        int max_iter_in = 10,
        double var_floor_in = 0.0,
        double weight_floor_in = 0.0,
        bool verbose_in = false
    );
    void map(
        mog_diag& model_in,
        mog_diag& prior_model,
        array<vec>& X_in,
        int max_iter_in = 10,
        double alpha_in = 0.5,
        double var_floor_in = 0.0,
        double weight_floor_in = 0.0,
        bool verbose_in = false
    );

protected:
    bool verbose; //! Whether we print the progress
    int N;        //! number of training vectors
    int max_iter; //! Maximum number of iterations
    double** c_X; //! 'C' pointers to training vectors
    double var_floor;
    double weight_floor;

    void inline update_internals();
    void inline sanitise_params();
    double ml_update_params();
    void ml_iterate();

private:
    vec tmpvecK;
    vec tmpvecD;
    vec acc_loglhood_K;

    array<vec> acc_means;
    array<vec> acc_covs;

    double* c_tmpvecK;
    double* c_tmpvecD;
    double* c_acc_loglhood_K;

    double** c_acc_means;
    double** c_acc_covs;
};

// /*!
//   \ingroup MOG
//   \author Conrad Sanderson
//
//   Maximum Likelihood Expectation Maximisation based optimisation of the
//   parameters of an instance of the MOG_diag class. The seed values
//  (starting points) are typically first obtained via MOG_diag_kmeans().
//   See [CSB06] and the references therein for detailed mathematical descriptions.
//
//   - [CSB06]
//     <a href="http://ieeexplore.ieee.org/xpl/abs_free.jsp?arNumber=1561601">
//     F. Cardinaux, C. Sanderson and S. Bengio,
//     "User authentication via adapted statistical models of face images",
//     IEEE Transactions on Signal Processing, Vol 54, No. 1, 2006, pp. 361-373.
//     </a>
//
//   \param model_in The model to optimise (MOG_diag)
//   \param X_in The training data (array of vectors)
//   \param max_iter_in Maximum number of iterations. Default is 10.
//   \param var_floor_in Variance floor (lowest allowable variance).  Default is 0.0 (but see the
//   note below)
//   \param weight_floor_in  Weight floor (lowest allowable weight).  Default is 0.0 (but see the
//   note below)
//   \param verbose_in  Whether progress in printed.  Default is false.
//
//   \note The variance and weight floors are set to std::numeric_limits<double>::min()
//         if they are below that value. As such, they are machine dependant.
//         The largest allowable weight floor is 1/K, where K is the number of Gaussians.
///
void mog_diag_ml(
    mog_diag& model_in,
    array<vec>& X_in,
    int max_iter_in = 10,
    double var_floor_in = 0.0,
    double weight_floor_in = 0.0,
    bool verbose_in = false
);

// /*!
//   NOT YET IMPLEMENTED.
//   Maximum a Posteriori (MAP) Expectation Maximisation optimiser for Mixtures of Gaussians.

// \param model_in The model to optimise (MOG_diag)
// \param prior_model_in The model representing the prior
// \param X_in The training data (array of vectors)
// \param max_iter_in Maximum number of iterations
// \param alpha_in Coefficient for combining the parameters with the prior.  0 <= _alpha <= 1.
// \param var_floor_in Variance floor (lowest allowable variance).  Set to 0.0 to use the default.
// \param weight_floor_in  Weight floor (lowest allowable weight).  Set to 0.0 to use the default.
// \param verbose_in ADD DOCUMENTATION HERE

// \note NOT YET IMPLEMENTED.
// \note The variance and weight floors are set to std::numeric_limits<double>::min() if they are
// below that value.
//       The largest allowable weight floor is 1/K, where K is the number of Gaussians.
// */
void mog_diag_map(
    mog_diag& model_in,
    mog_diag& prior_model_in,
    array<vec>& X_in,
    int max_iter_in = 10,
    double alpha_in = 0.5,
    double var_floor_in = 0.0,
    double weight_floor_in = 0.0,
    bool verbose_in = false
);

} // namespace ba7lya::dsp

