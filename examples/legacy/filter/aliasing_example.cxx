// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file aliasing_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-14
/// @copyright Copyright (c) 2026
///

#include <cmath>
#include <iostream>

int main() {
    float fs = 1000.0f; // 采样率
    float f_nyquist = fs / 2.0f;

    // 测试几个频率
    float test_freqs[] = { 300.0f, 700.0f, 1300.0f, 1700.0f, 2300.0f };

    std::cout << "fs = " << fs << " Hz, f_nyquist = " << f_nyquist << " Hz\n";
    std::cout << "f(Hz)\t方法1\t方法2\tround(f/fs)\t正确混叠频率\n";
    std::cout << "----------------------------------------------------\n";

    for (float f : test_freqs) {
        // 方法1
        int k1 = static_cast<int>(std::floor(f / f_nyquist));

        // 方法2
        int k2 = static_cast<int>(std::floor((f + f_nyquist) / fs));

        // 正确方法
        int k_correct = static_cast<int>(std::round(f / fs));

        // 计算混叠频率
        float f_alias1 = std::abs(f - k1 * fs);
        float f_alias2 = std::abs(f - k2 * fs);
        float f_alias_correct = std::abs(f - k_correct * fs);

        // 确保在 [0, f_nyquist] 范围内
        while (f_alias1 > f_nyquist) { f_alias1 = std::abs(f_alias1 - fs); }
        while (f_alias2 > f_nyquist) { f_alias2 = std::abs(f_alias2 - fs); }
        while (f_alias_correct > f_nyquist) { f_alias_correct = std::abs(f_alias_correct - fs); }

        std::cout << f << "\t" << k1 << "\t" << k2 << "\t" << k_correct << "\t\t" << f_alias_correct
                  << " Hz\n";
    }

    return 0;
}
