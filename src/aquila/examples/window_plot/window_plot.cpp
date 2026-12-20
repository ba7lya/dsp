// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/source/window/BarlettWindow.h"
#include "aquila/source/window/BlackmanWindow.h"
#include "aquila/source/window/FlattopWindow.h"
#include "aquila/source/window/HammingWindow.h"
#include "aquila/source/window/HannWindow.h"
#include "aquila/source/window/RectangularWindow.h"
#include "aquila/tools/TextPlot.h"

int main(int argc, char *argv[])
{
    const std::size_t LENGTH = 65;
    Aquila::text_plot plot;

    Aquila::barlett_window barlett(LENGTH);
    plot.set_title("Barlett");
    plot.plot(barlett);

    Aquila::blackman_window blackman(LENGTH);
    plot.set_title("Blackman");
    plot.plot(blackman);

    Aquila::flattop_window flattop(LENGTH);
    plot.set_title("Flattop");
    plot.plot(flattop);

    Aquila::hamming_window hamming(LENGTH);
    plot.set_title("Hamming");
    plot.plot(hamming);

    Aquila::hann_window hann(LENGTH);
    plot.set_title("Hann");
    plot.plot(hann);

    Aquila::rectangular_window rect(LENGTH);
    plot.set_title("Rectangular");
    plot.plot(rect);

    return 0;
}
