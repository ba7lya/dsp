// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file mog_diag_kmeans.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief K-means based optimiser for Mixture of Gaussians
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#pragma once

#include <itpp/base/base_exports.h>
#include <itpp/stat/mog_diag.h>

namespace ba7lya::dsp {

///
/// @brief K-means based optimiser for Mixture of Gaussians
///
class mog_diag_kmeans_sup : public mog_diag {
public:
    mog_diag_kmeans_sup() { verbose = false; }

    ~mog_diag_kmeans_sup() {}

    void run(
        mog_diag& model_in,
        array<vec>& X_in,
        int max_iter_in = 10,
        double trust_in = 0.5,
        bool normalise_in = true,
        bool verbose_in = false
    );

protected:
    inline double dist(const double* x, const double* y) const;
    void assign_to_means();
    void recalculate_means();
    bool dezombify_means();
    double measure_change() const;
    void initial_means();
    void iterate();
    void calc_means();
    void calc_covs();
    void calc_weights();
    void normalise_vectors();
    void unnormalise_vectors();
    void unnormalise_means();

    /// @brief Maximum number of iterations
    int max_iter;

    /// \brief trust factor, where 0 <= trust <= 1.
    /// \note The higher the trust factor, the more we trust the estimates of covariance matrices
    /// and weights.
    double trust;

    /// @brief Whether we print the progress
    bool verbose;

    /// @brief number of training vectors
    int N;

    /// @brief 'C' pointers to training vectors
    double** c_X;

    /// @brief means from the previous iteration, used to measure progress
    array<vec> means_old;

    /// @brief 'C' pointers to old means
    double** c_means_old;

    /// @brief contains indices of vectors assigned to each mean
    array<ivec> partitions;

    /// @brief 'C' pointers to partition vectors
    int** c_partitions;

    /// @brief keeps a count of the number of vectors assigned to each mean
    ivec count;

    /// @brief 'C' pointer to the count vector
    int* c_count;

private:
    vec norm_mu;
    double* c_norm_mu;

    vec norm_sd;
    double* c_norm_sd;

    vec tmpvec;
    double* c_tmpvec;
};

///
/// @brief K-means based optimisation (training) of the parameters of an instance of the MOG_diag
/// class. The obtained parameters are typically used as a seed by MOG_diag_ML().
///
/// \param model_in The model to optimise
/// \param X_in The training data
/// \param max_iter_in Maximum number of iterations. Default is 10.
/// \param trust_in The trust factor, where 0 <= \c trust_in <= 1.  Default is 0.5.
/// \param normalise_in Use normalised distance measure (in effect). Default is true.
/// \param verbose_in Whether to print progress. Default is false.
///
/// \note The higher the trust factor, the more we trust the estimates of covariance matrices and
/// weights. Set this to 1.0 only if you have plenty of training data. One rule of thumb is to have
/// 10*D vectors per Gaussian, where D is the dimensionality of the vectors. For smaller amounts of
/// data, a lower trust factor will help (but not completely avoid) the EM algorithm ( used in
/// MOG_diag_ML() ) from getting stuck in a local minimum.
///
/// \note Setting \c normalise_in to true causes the the training
/// data to be normalised to zero mean and unit variance prior
/// to running the k-means algorithm.  The data is unnormalised
/// before returning.  The normalisation helps clustering when
/// the range of values varies greatly between dimensions.
/// e.g. dimension 1 may have values in the [-1,+1] interval,
/// while dimension 2 may have values in the [-100,+100] interval.
/// Without normalisation, the distance between vectors is
/// dominated by dimension 2.
///
void mog_diag_kmeans(
    mog_diag& model_in,
    array<vec>& X_in,
    int max_iter_in = 10,
    double trust_in = 0.5,
    bool normalise_in = true,
    bool verbose_in = false
);

} // namespace ba7lya::dsp
