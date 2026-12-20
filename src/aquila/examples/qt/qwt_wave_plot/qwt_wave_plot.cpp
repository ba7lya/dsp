// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include <algorithm>
#include <QApplication>
#include <QMainWindow>
#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_series_data.h>


class signal_source_data : public QwtSeriesData<QPointF>
{
public:
    signal_source_data(const Aquila::signal_source& source):
        m_source(source)
    {
    }

    std::size_t size() const
    {
        return m_source.get_samples_count();
    }

    QRectF bounding_rect() const
    {
        return qwtBoundingRect(*this);
    }

    QPointF sample(std::size_t i) const
    {
        return QPointF(i / m_source.get_sample_frequency(), m_source.sample(i));
    }

private:
    const Aquila::signal_source& m_source;
};


int main(int argc, char *argv[])
{
    const std::size_t SIZE = 256;
    const Aquila::FrequencyType sampleFrequency = 1024;

    Aquila::sine_generator generator(sampleFrequency);
    generator.set_amplitude(5).set_frequency(64).generate(SIZE);

    QApplication a(argc, argv);
    auto plot = new QwtPlot();
    plot->set_title("Wave plot");
    plot->setAxisTitle(QwtPlot::xBottom, "time [s]");
    plot->setAxisTitle(QwtPlot::yLeft, "sample value");

    auto curve = new QwtPlotCurve();
    curve->setPen(Qt::blue, 1);
    curve->setRenderHint(QwtPlotItem::RenderAntialiased, true);

    auto data = new signal_source_data(generator);
    curve->setSamples(data);
    curve->attach(plot);

    plot->show();
    return a.exec();
}
