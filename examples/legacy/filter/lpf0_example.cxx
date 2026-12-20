// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file lpf_example_0.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#include "lpf0.hxx"

using namespace ba7lya::dsp;

// 使用示例
int main() {
    // 创建测试数据
    std::vector<float> data = { 1.0f, 0.8f, 0.6f, 0.4f, 0.2f, 0.0f, -0.2f, -0.4f, -0.6f, -0.8f };

    // 滤波参数
    float cutoff = 100.0f; // 100 Hz
    float fs = 1000.0f;    // 1000 Hz 采样率

    // 执行滤波
    auto filtered = simple_low_pass_batch(data, cutoff, fs);

    // 输出结果
    for (size_t i = 0; i < data.size(); i++) {
        std::cout << "原始: " << data[i] << " -> 滤波后: " << filtered[i] << std::endl;
    }

    return 0;
}
