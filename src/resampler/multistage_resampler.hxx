///
/// @file multistage_resampler.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-07
/// @copyright Copyright (c) 2026
///

#pragma once

namespace ba7lya::dsp {

///
/// @brief 多级重采样
///
class MultistageResampler {
private:
    std::vector<std::pair<int, int>> stages; // 每级的 L/M

public:
    // 添加重采样级
    void addStage(int L, int M) { stages.emplace_back(L, M); }

    // 多级重采样
    std::vector<double> resample(const std::vector<double>& input) {
        std::vector<double> current = input;

        for (const auto& [L, M] : stages) {
            Resampler stage_resampler(L, M);
            current = stage_resampler.rationalResample(current);
        }

        return current;
    }

    // 计算总重采样比
    double getOverallRatio() {
        double ratio = 1.0;
        for (const auto& [L, M] : stages) { ratio *= static_cast<double>(L) / M; }
        return ratio;
    }
};

///
/// @brief 大比例重采样的多级实现
///
class MultistageResampler {
private:
    struct ResamplingStage {
        bool is_upsampling;
        int factor;
        std::unique_ptr<Filter> filter;
    };

    std::vector<ResamplingStage> stages;

public:
    // 添加下采样级（需要抗混叠滤波）
    void addDownsamplingStage(int factor, double input_fs) {
        double output_fs = input_fs / factor;
        stages.push_back({ .is_upsampling = false,
                           .factor = factor,
                           .filter = make_unique<AntiAliasFilter>(input_fs, output_fs) });
    }

    // 添加上采样级（需要抗镜像滤波）
    void addUpsamplingStage(int factor, double input_fs) {
        double output_fs = input_fs * factor;
        stages.push_back({ .is_upsampling = true,
                           .factor = factor,
                           .filter = make_unique<AntiImagingFilter>(input_fs, output_fs, factor) });
    }

    std::vector<double> process(const std::vector<double>& input) {
        std::vector<double> signal = input;

        for (const auto& stage : stages) {
            if (stage.is_upsampling) { // 上采样流程
                signal = insertZeros(signal, stage.factor);
                signal = stage.filter->apply(signal);
            }
            else { // 下采样流程
                signal = stage.filter->apply(signal);
                signal = downsample(signal, stage.factor);
            }
        }

        return signal;
    }
};

} // namespace ba7lya::dsp
