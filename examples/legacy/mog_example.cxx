// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file mog_example.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief MOG Mixture of Gaussians (MOG)
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#include <itpp/itbase.h>
#include <itpp/stat/histogram.h>
#include <itpp/stat/misc_stat.h>
#include <itpp/stat/mog_diag.h>
#include <itpp/stat/mog_diag_em.h>
#include <itpp/stat/mog_diag_kmeans.h>
#include <itpp/stat/mog_generic.h>

int main(int argc, const char* argv[]) {
    array<vec> X;
    // ... fill X with vectors ...
    int K = 3;  // specify the number of Gaussians
    int D = 10; // specify the dimensionality of vectors
    mog_diag model(K, D);
    // initial optimisation using 10 iterations of k-means
    mog_diag_kmeans(model, X, 10, 0.5, true, true);
    // final optimisation using 10 iterations of ML version of EM
    mog_diag_ml(model, X, 10, 0.0, 0.0, true);
    // find the average log likelihood of X
    double avg = model.avg_log_lhood(X);
    return 0;
}
