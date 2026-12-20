// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file Mfcc.cpp
 *
 * Calculation of MFCC signal features.
 *
 * This file is part of the Aquila DSP library.
 * Aquila is free software, licensed under the MIT/X11 License. A copy of
 * the license is provided with the library in the LICENSE file.
 *
 * @package Aquila
 * @version 3.0.0-dev
 * @author Zbigniew Siciarz
 * @date 2007-2014
 * @license http://www.opensource.org/licenses/mit-license.php MIT
 * @since 3.0.0
 */

#include "Mfcc.h"
#include "Dct.h"
#include "../source/SignalSource.h"
#include "../filter/MelFilterBank.h"

namespace Aquila
{
    /**
     * Calculates a set of MFCC features from a given source.
     *
     * @param source input signal
     * @param numFeatures how many features to calculate
     * @return vector of MFCC features of length numFeatures
     */
    std::vector<double> mfcc::calculate(const signal_source &source,
                                        std::size_t numFeatures)
    {
        auto spectrum = m_fft->fft(source.to_array());

        Aquila::mel_filter_bank bank(source.get_sample_frequency(), m_inputSize);
        auto filterOutput = bank.apply_all(spectrum);

        Aquila::dct_transform dct;
        return dct.dct(filterOutput, numFeatures);
    }
}
