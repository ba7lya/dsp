// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file window_factory.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#include "window_factory.hxx"

namespace ba7lya::dsp {

std::unique_ptr<window> window_factory::create(window_type type) {
    switch (type) {
    case window_type::RECTANGULAR:     return std::make_unique<rectangular_window>();
    case window_type::BARTLETT:        return std::make_unique<bartlett_window>();
    case window_type::HANN:            return std::make_unique<hanning_window>();
    case window_type::HAMMING:         return std::make_unique<hamming_window>();
    case window_type::BLACKMAN:        return std::make_unique<blackman_window>();
    case window_type::BLACKMAN_HARRIS: return std::make_unique<blackman_harris_window>();
    case window_type::KAISER:          return std::make_unique<kaiser_window>(8.0);
    case window_type::FLAT_TOP:        return std::make_unique<flattop_window>();
    case window_type::GAUSSIAN:        return std::make_unique<gaussian_window>(0.4);
    case window_type::TUKEY:           return std::make_unique<tukey_window>(0.5);
    default:                           throw std::invalid_argument("unknown window type");
    }
}

std::unique_ptr<window> window_factory::create(const window_params& params) {
    auto window = create(params.type);

    // 设置特定参数
    if (params.type == window_type::KAISER) {
        if (auto kaiser = dynamic_cast<kaiser_window*>(window.get())) {
            kaiser->set_beta(params.beta);
        }
    }
    else if (params.type == window_type::GAUSSIAN) {
        if (auto gaussian = dynamic_cast<gaussian_window*>(window.get())) {
            gaussian->set_sigma(params.sigma);
        }
    }
    else if (params.type == window_type::TUKEY) {
        if (auto tukey = dynamic_cast<tukey_window*>(window.get())) { tukey->set_ratio(params.r); }
    }

    return window;
}

std::vector<window_type> window_factory::get_available_windows() {
    return { window_type::RECTANGULAR, //
             window_type::BARTLETT,
             window_type::HANN,
             window_type::HAMMING,
             window_type::BLACKMAN,
             window_type::BLACKMAN_HARRIS,
             window_type::KAISER,
             window_type::FLAT_TOP,
             window_type::GAUSSIAN,
             window_type::TUKEY };
}

std::map<window_type, std::string> window_factory::window_names() {
    return {
        { window_type::RECTANGULAR,     "Rectangular"           },
        { window_type::BARTLETT,        "Bartlett (Triangular)" },
        { window_type::HANN,            "Hann"                  },
        { window_type::HAMMING,         "Hamming"               },
        { window_type::BLACKMAN,        "Blackman"              },
        { window_type::BLACKMAN_HARRIS, "Blackman-Harris"       },
        { window_type::KAISER,          "Kaiser"                },
        { window_type::FLAT_TOP,        "Flat-Top"              },
        { window_type::GAUSSIAN,        "Gaussian"              },
        { window_type::TUKEY,           "Tukey"                 }
    };
}

} // namespace ba7lya::dsp
