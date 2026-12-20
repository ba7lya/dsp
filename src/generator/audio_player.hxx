// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file audio_player.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

#pragma once

#include <iostream>
#include <vector>

#ifdef _WIN32
#include <Windows.h>
#pragma comment(lib, "winmm.lib")
#else
#include <unistd.h>
#endif

namespace ba7lya::dsp {

#ifdef _WIN32

///
/// @brief 实时音频播放(Windows实现)
///
class audio_player {
private:
    HWAVEOUT hWaveOut = nullptr;
    WAVEFORMATEX waveFormat = {};
    std::vector<short> audioBuffer;

public:
    bool initialize(const std::vector<double>& samples, int sampleRate) {
        // 配置波形格式
        waveFormat.wFormatTag = WAVE_FORMAT_PCM;
        waveFormat.nChannels = 1;
        waveFormat.nSamplesPerSec = sampleRate;
        waveFormat.wBitsPerSample = 16;
        waveFormat.nBlockAlign = waveFormat.nChannels * waveFormat.wBitsPerSample / 8;
        waveFormat.nAvgBytesPerSec = waveFormat.nSamplesPerSec * waveFormat.nBlockAlign;
        waveFormat.cbSize = 0;

        // 转换音频数据
        audioBuffer.resize(samples.size());
        for (size_t i = 0; i < samples.size(); ++i) {
            audioBuffer[i] = static_cast<short>(samples[i] * 32767.0);
        }

        // 打开音频设备
        MMRESULT result = waveOutOpen(&hWaveOut, WAVE_MAPPER, &waveFormat, 0, 0, CALLBACK_NULL);
        if (result != MMSYSERR_NOERROR) {
            std::cerr << "无法打开音频设备" << std::endl;
            return false;
        }

        return true;
    }

    bool play() {
        if (!hWaveOut) { return false; }

        WAVEHDR waveHeader = {};
        waveHeader.lpData = reinterpret_cast<LPSTR>(audioBuffer.data());
        waveHeader.dwBufferLength = audioBuffer.size() * sizeof(short);
        waveHeader.dwFlags = 0;

        // 准备并播放
        waveOutPrepareHeader(hWaveOut, &waveHeader, sizeof(WAVEHDR));
        waveOutWrite(hWaveOut, &waveHeader, sizeof(WAVEHDR));

        // 等待播放完成
        while ((waveHeader.dwFlags & WHDR_DONE) == 0) { Sleep(100); }

        // 清理
        waveOutUnprepareHeader(hWaveOut, &waveHeader, sizeof(WAVEHDR));
        waveOutClose(hWaveOut);
        hWaveOut = nullptr;

        return true;
    }

    ~audio_player() {
        if (hWaveOut) { waveOutClose(hWaveOut); }
    }
};

#endif // _WIN32

} // namespace ba7lya::dsp
