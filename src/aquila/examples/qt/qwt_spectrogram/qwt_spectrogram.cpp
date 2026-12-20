// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/functions.h"
#include "aquila/source/WaveFile.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/source/FramesCollection.h"
#include "aquila/transform/Spectrogram.h"
#include <QApplication>
#include <QMainWindow>
#include <QVector>
#include <qwt_color_map.h>
#include <qwt_matrix_raster_data.h>
#include <qwt_plot.h>
#include <qwt_plot_spectrogram.h>

class spectrogram_data : public QwtMatrixRasterData
{
public:
    spectrogram_data(const Aquila::spectrogram& spectrogram):
        m_spectrogram(spectrogram)
    {
        const std::size_t width = m_spectrogram.get_frame_count();
        const std::size_t height = m_spectrogram.get_spectrum_size() / 2;
        QVector<double> values;
        double maxValue = 0.0;
        for (std::size_t y = 0; y < height; ++y)
        {
            for (std::size_t x = 0; x < width; ++x)
            {
                auto val = Aquila::db(m_spectrogram.get_point(x, y));
                values << val;
                if (val > maxValue)
                {
                    maxValue = val;
                }
            }
        }
        setValueMatrix(values, width);
        setInterval(Qt::XAxis, QwtInterval(0.0, width));
        setInterval(Qt::YAxis, QwtInterval(0.0, height));
        setInterval(Qt::ZAxis, QwtInterval(0.0, maxValue));
    }

private:
    const Aquila::spectrogram& m_spectrogram;
};


int main(int argc, char *argv[])
{
    const Aquila::FrequencyType sampleFrequency = 44100;
    const std::size_t SIZE = sampleFrequency * 2;

    Aquila::signal_source* source = nullptr;
    if (argc >= 2)
    {
        source = new Aquila::wave_file(argv[1]);
    }
    else
    {
        auto generator = new Aquila::sine_generator(sampleFrequency);
        generator->set_amplitude(5).set_frequency(1000).generate(SIZE);
        source = generator;
    }

    Aquila::frames_collection frames(*source, 1024);
    Aquila::spectrogram spectrogram(frames);

    QApplication a(argc, argv);
    auto plot = new QwtPlot();
    plot->set_title("Spectrogram");

    auto plotSpectrogram = new QwtPlotSpectrogram();
    QwtLinearColorMap colorMap(Qt::black, Qt::red);
    colorMap.addColorStop(0.3, Qt::darkBlue);
    colorMap.addColorStop(0.4, Qt::blue);
    colorMap.addColorStop(0.65, Qt::green);
    colorMap.addColorStop(0.85, Qt::yellow);
    plotSpectrogram->setColorMap(&colorMap);
    auto data = new spectrogram_data(spectrogram);
    plotSpectrogram->setData(data);
    plotSpectrogram->attach(plot);

    plot->show();
    return a.exec();
}
