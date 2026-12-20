// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///

#pragma once

#include <functional>
#include <map>

#include "filter.hxx"

namespace ba7lya::dsp {

///
/// @brief 滤波器工厂
///
class filter_factory {
public:
    using FilterCreator = std::function<std::unique_ptr<filter>()>;

    /// @brief 获取工厂单例
    static filter_factory& instance();

    /// @brief 注册滤波器实现
    void register_filter(const std::string& name, FilterCreator creator);

    /// @brief 创建滤波器
    /// @param name 滤波器名称
    /// @return 滤波器智能指针
    std::unique_ptr<filter> create_filter(const std::string& name);

    /// @brief 创建轴承专用滤波器
    std::unique_ptr<IBearingFilter> create_bearing_filter();

    /// @brief 获取可用滤波器列表
    std::vector<std::string> get_available_filters() const;

private:
    filter_factory();
    void register_default_filters();

    std::mutex mtx_;
    std::map<std::string, FilterCreator> creators_;
};

} // namespace ba7lya::dsp
