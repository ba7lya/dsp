// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file histogram_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-21
/// @copyright Copyright (c) 2026
///

#include "histogram.hxx"

using namespace ba7lya::dsp;

int main(int argc, const char* argv[]) {
    // Create histogram with 100 bins spanning from 0 to 99
    // (leftmost bin is centered at 0, rightmost bin is centerd at 99).
    Histogram<double> hist(0, 99, 100);

    // Compute histogram of 100 random variables taken from normal distribution
    hist.update(randn(100));

    double bin5_center = hist.get_bin_center(5); // Get position of bin number 5
    int bin5_counter = hist.get_bin(5);          // Get corresponding bin counter
    double bin5_left = hist.get_bin_left(5);     // Get bin 5 left boundary:

    vec my_data_pdf = hist.get_pdf(); // compute PDF of experimental data
    vec my_data_cdf = hist.get_cdf(); // compute CDF of experimental data

    return 0;
}
