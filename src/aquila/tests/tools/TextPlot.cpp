// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/source/generator/SineGenerator.h"
#include "aquila/tools/TextPlot.h"
#include "aquila/transform/FftFactory.h"
#include "UnitTest++/UnitTest++.h"
#include <cstddef>
#include <sstream>
#include <vector>


SUITE(text_plot)
{
    auto expectedSinePlot =
        "\nData plot\n"
        "   ***             ***             ***             ***          \n"
        "                                                                \n"
        "  *   *           *   *           *   *           *   *         \n"
        "                                                                \n"
        " *     *         *     *         *     *         *     *        \n"
        "                                                                \n"
        "                                                                \n"
        "        *               *               *               *       \n"
        "*               *               *               *               \n"
        "                                                                \n"
        "                                                                \n"
        "         *     *         *     *         *     *         *     *\n"
        "                                                                \n"
        "          *   *           *   *           *   *           *   * \n"
        "                                                                \n"
        "           ***             ***             ***             ***  \n";

    auto expectedSpectrum =
        "\nSpectrum\n"
        "    *                           \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "                                \n"
        "**** ***************************\n";

    TEST(DefaultTitle)
    {
        Aquila::text_plot plot;
        CHECK_EQUAL(plot.get_title(), "Data plot");
    }

    TEST(CustomTitle)
    {
        Aquila::text_plot plot;
        plot.set_title("My plot");
        CHECK_EQUAL(plot.get_title(), "My plot");
    }

    TEST(DefaultSize)
    {
        Aquila::text_plot plot;
        CHECK_EQUAL(plot.get_width(), 64u);
        CHECK_EQUAL(plot.get_height(), 16u);
    }

    TEST(CustomSize)
    {
        Aquila::text_plot plot;
        plot.set_size(80, 12);
        CHECK_EQUAL(plot.get_width(), 80u);
        CHECK_EQUAL(plot.get_height(), 12u);
    }

    TEST(PlotSineWave)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        std::stringstream out;
        Aquila::text_plot plot("Data plot", out);
        plot.plot(generator);
        CHECK_EQUAL(expectedSinePlot, out.str());
    }

    TEST(PlotSineWaveFromArray)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        std::stringstream out;
        Aquila::text_plot plot("Data plot", out);
        plot.plot(generator.to_array(), generator.length());
        CHECK_EQUAL(expectedSinePlot, out.str());
    }

    TEST(PlotSineWaveFromVector)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        auto arr = generator.to_array();
        std::vector<double> vec(arr, arr + generator.length());
        std::stringstream out;
        Aquila::text_plot plot("Data plot", out);
        plot.plot(vec);
        CHECK_EQUAL(expectedSinePlot, out.str());
    }

    TEST(PlotSpectrum)
    {
        Aquila::sine_generator generator(128);
        generator.set_amplitude(1).set_frequency(8).generate(64);
        auto fft = Aquila::fft_factory::get_fft(generator.length());
        Aquila::spectrum_type spectrum = fft->fft(generator.to_array());
        std::stringstream out;
        Aquila::text_plot plot("Spectrum", out);
        plot.plot_spectrum(spectrum);
        CHECK_EQUAL(expectedSpectrum, out.str());
    }
}
