// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file window_factory.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

#include <memory>
#include <string>

#include "window.hxx"
#include "window_analyzer.hxx"
#include "window_factory.hxx"

namespace ba7lya::dsp {

///
/// @brief 窗函数工厂(工厂模式)
///
class window_factory {
public:
    static std::unique_ptr<window> create(window_type type);
    static std::unique_ptr<window> create(const window_params& params);
    static std::vector<window_type> get_available_windows();
    static std::map<window_type, std::string> window_names();
};

///
/// @brief 窗函数生成器(策略模式)
///
class window_generator {
public:
    window_generator(window_type type = window_type::HANNING, int size = 1024) {
        params.type = type;
        params.size = size;
        window_strategy = window_factory::create(type);
    }

    // 重新配置
    void reconfigure(const window_params& new_params) {
        params = new_params;
        window_strategy = window_factory::create(new_params.type);
    }

    // 生成窗
    std::vector<double> generate() {
        return window_strategy->generate(params.size, params.symmetric);
    }

    // 应用窗
    template<typename T>
    void apply(std::vector<T>& signal) {
        if constexpr (std::is_same_v<T, double>) { window_strategy->apply(signal); }
        else if constexpr (std::is_same_v<T, std::complex<double>>) {
            window_strategy->apply(signal);
        }
        else { static_assert(sizeof(T) == 0, "Unsupported type for window application"); }
    }

    window_metrics get_metrics() {
        auto window = generate();
        return calc_metrics(window);
    }

private:
    std::unique_ptr<window> window_strategy;
    window_params params;
};

} // namespace ba7lya::dsp
