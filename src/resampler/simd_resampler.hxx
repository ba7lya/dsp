// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file simd_resampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#ifdef __AVX2__ // 使用SIMD优化

#include <immintrin.h>

namespace ba7lya::dsp {

class simd_resampler {
public:
    // AVX2优化的滤波器应用
    vector<double> apply_filter_avx2(const vector<double>& input, const vector<double>& coeffs) {
        int n = input.size();
        int m = coeffs.size();
        vector<double> output(n, 0.0);

        for (int i = 0; i < n; i += 8) {
            __m256d accum = _mm256_setzero_pd();

            for (int k = 0; k < m; k++) {
                int idx = i - k;
                if (idx >= 0) {
                    __m256d input_vec = _mm256_loadu_pd(&input[idx]);
                    __m256d coeff_vec = _mm256_set1_pd(coeffs[k]);
                    accum = _mm256_fmadd_pd(input_vec, coeff_vec, accum);
                }
            }

            _mm256_storeu_pd(&output[i], accum);
        }

        return output;
    }
};

} // namespace ba7lya::dsp

#endif
