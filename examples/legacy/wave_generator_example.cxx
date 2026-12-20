// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file wave_generator_example.cxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-03-24
/// @copyright Copyright (c) 2026
///

// 示例使用
int main() {
    std::cout << "=== C++ 正弦波发生器 ===" << std::endl;

    // 配置音频参数
    AudioFormat format;
    format.sampleRate = 44100; // CD音质
    format.bitsPerSample = 16; // 16位
    format.channels = 1;       // 单声道
    format.duration = 3;       // 3秒

    // 示例1: 基本正弦波
    {
        std::cout << "\n1. 生成440Hz正弦波 (A4音)" << std::endl;
        SineWaveGenerator sineGen(440.0, 0.7);
        sineGen.set_format(format);

        auto samples = sineGen.generate_wave();
        AudioFileWriter::saveAsWav("sine_440Hz.wav", samples, format);
        AudioFileWriter::saveAsCSV("sine_440Hz.csv", samples, format.sampleRate);
    }

    // 示例2: 方波
    {
        std::cout << "\n2. 生成1kHz方波" << std::endl;
        SquareWaveGenerator squareGen(1000.0, 0.5);
        squareGen.set_format(format);

        auto samples = squareGen.generate_wave();
        AudioFileWriter::saveAsWav("square_1kHz.wav", samples, format);
    }

    // 示例3: 锯齿波
    {
        std::cout << "\n3. 生成500Hz锯齿波" << std::endl;
        SawtoothWaveGenerator sawGen(500.0, 0.6);
        sawGen.set_format(format);

        auto samples = sawGen.generate_wave();
        AudioFileWriter::saveAsWav("sawtooth_500Hz.wav", samples, format);
    }

    // 示例4: 三角波
    {
        std::cout << "\n4. 生成300Hz三角波" << std::endl;
        TriangleWaveGenerator triGen(300.0, 0.5);
        triGen.set_format(format);

        auto samples = triGen.generate_wave();
        AudioFileWriter::saveAsWav("triangle_300Hz.wav", samples, format);
    }

    // 示例5: 白噪声
    {
        std::cout << "\n5. 生成白噪声" << std::endl;
        NoiseGenerator noiseGen(0.3);
        noiseGen.set_format(format);

        auto samples = noiseGen.generate_wave();
        AudioFileWriter::saveAsWav("white_noise.wav", samples, format);
    }

    // 示例6: 带谐波的正弦波
    {
        std::cout << "\n6. 生成带谐波的正弦波" << std::endl;
        SineWaveGenerator richSineGen(220.0, 0.5);
        richSineGen.set_format(format);

        // 添加谐波
        std::vector<double> harmonicAmps = { 0.3, 0.2, 0.1, 0.05 }; // 2,3,4,5次谐波
        auto samples = richSineGen.generate_with_harmonics(harmonicAmps);
        AudioFileWriter::saveAsWav("rich_sine.wav", samples, format);
    }

    // 示例7: 和弦（多频率）
    {
        std::cout << "\n7. 生成C大调和弦 (C-E-G)" << std::endl;
        MultiSineGenerator chordGen(format);

        // C4, E4, G4
        chordGen.add_component(261.63, 0.3); // C4
        chordGen.add_component(329.63, 0.3); // E4
        chordGen.add_component(392.00, 0.3); // G4

        auto samples = chordGen.generate_wave();
        AudioFileWriter::saveAsWav("c_major_chord.wav", samples, format);
    }

    // 示例8: 频率调制
    {
        std::cout << "\n8. 生成FM调制正弦波" << std::endl;
        SineWaveGenerator fmGen(440.0, 0.5);
        fmGen.set_modulation(0.2, 10.0); // 深度0.2, 调制频率10Hz
        fmGen.set_format(format);

        auto samples = fmGen.generate_wave();
        AudioFileWriter::saveAsWav("fm_sine.wav", samples, format);
    }

    // 示例9: 扫频信号
    {
        std::cout << "\n9. 生成扫频信号 (100Hz-1000Hz)" << std::endl;
        std::vector<double> samples(format.get_total_samples());
        double startFreq = 100.0;
        double endFreq = 1000.0;

        for (int i = 0; i < format.get_total_samples(); ++i) {
            double t = static_cast<double>(i) / format.sampleRate;
            double freq = startFreq + (endFreq - startFreq) * (t / format.duration);
            samples[i] = 0.5 * sin(TWO_PI * freq * t);
        }

        AudioFileWriter::saveAsWav("sweep.wav", samples, format);
    }

    std::cout << "\n=== 所有波形生成完成 ===" << std::endl;
    std::cout << "已生成9个WAV文件，可以使用音频软件播放" << std::endl;

    // 可选：播放第一个生成的音频
#ifdef _WIN32
    std::cout << "\n是否播放第一个音频文件? (y/n): ";
    char choice;
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        SineWaveGenerator sineGen(440.0, 0.5);
        sineGen.set_format(format);
        auto samples = sineGen.generate_wave();

        audio_player player;
        if (player.initialize(samples, format.sampleRate)) {
            std::cout << "正在播放440Hz正弦波..." << std::endl;
            player.play();
        }
    }
#endif

    return 0;
}
