// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file audio_file_writer.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace ba7lya::dsp {

///
/// @brief 音频文件写入类
///
class audio_file_writer {
public:
    /// @brief 保存为WAV文件
    /// @param filename
    /// @param samples
    /// @param format
    /// @return
    static bool save_as_wav(
        const std::string& filename,
        const std::vector<double>& samples,
        const audio_format& format
    ) {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "无法创建文件: " << filename << std::endl;
            return false;
        }

        // 计算WAV文件大小
        int dataSize = samples.size() * (format.bitsPerSample / 8);
        int fileSize = 36 + dataSize;

        // WAV文件头
        char header[44];

        // RIFF头
        strncpy(header, "RIFF", 4);
        *reinterpret_cast<int*>(header + 4) = fileSize;
        strncpy(header + 8, "WAVE", 4);

        // fmt子块
        strncpy(header + 12, "fmt ", 4);
        *reinterpret_cast<int*>(header + 16) = 16;  // PCM格式
        *reinterpret_cast<short*>(header + 20) = 1; // 音频格式 (PCM)
        *reinterpret_cast<short*>(header + 22) = format.channels;
        *reinterpret_cast<int*>(header + 24) = format.sampleRate;
        *reinterpret_cast<int*>(header + 28) = format.get_byte_rate();
        *reinterpret_cast<short*>(header + 32) = format.get_block_align();
        *reinterpret_cast<short*>(header + 34) = format.bitsPerSample;

        // data子块
        strncpy(header + 36, "data", 4);
        *reinterpret_cast<int*>(header + 40) = dataSize;

        // 写入文件头
        file.write(header, 44);

        // 写入音频数据
        if (format.bitsPerSample == 16) {
            for (double sample : samples) {
                // 转换为16位PCM
                short pcmSample = static_cast<short>(sample * 32767.0);
                file.write(reinterpret_cast<const char*>(&pcmSample), sizeof(short));
            }
        }
        else if (format.bitsPerSample == 8) {
            for (double sample : samples) {
                // 转换为8位PCM
                unsigned char pcmSample = static_cast<unsigned char>((sample + 1.0) * 127.5);
                file.write(reinterpret_cast<const char*>(&pcmSample), 1);
            }
        }
        else {
            std::cerr << "不支持的位深度: " << format.bitsPerSample << std::endl;
            return false;
        }

        file.close();
        std::cout << "文件已保存: " << filename << " (时长: " << format.duration
                  << "秒, 采样率: " << format.sampleRate << "Hz)" << std::endl;
        return true;
    }

    /// @brief 保存为CSV文件(用于分析)
    /// @param filename
    /// @param samples
    /// @param sampleRate
    /// @return
    static bool save_as_csv(
        const std::string& filename,
        const std::vector<double>& samples,
        int sampleRate
    ) {
        std::ofstream file(filename);
        if (!file.is_open()) { return false; }

        file << "时间(秒),振幅" << std::endl;
        double dt = 1.0 / sampleRate;

        for (size_t i = 0; i < samples.size(); ++i) {
            if (i % 100 == 0) { // 降低采样率保存，避免文件过大
                file << i * dt << "," << samples[i] << std::endl;
            }
        }

        file.close();
        return true;
    }
};

} // namespace ba7lya::dsp
