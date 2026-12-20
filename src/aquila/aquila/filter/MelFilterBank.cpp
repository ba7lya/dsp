// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file MelFilterBank.cpp
 *
 * A bank of number of Mel frequency triangular filters.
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
 * @since 0.3.3
 */

#include "MelFilterBank.h"

namespace Aquila
{
    /**
     * Creates all the filters in the bank.
     *
     * @param sampleFrequency sample frequency in Hz
     * @param length spectrum size of each filter
     * @param melFilterWidth filter width in Mel frequency scale
     * @param bankSize number of filters in the bank
     */
    mel_filter_bank::mel_filter_bank(FrequencyType sampleFrequency,
                                 std::size_t length,
                                 FrequencyType melFilterWidth,
                                 std::size_t bankSize):
        m_filters(), m_sampleFrequency(sampleFrequency), N(length)
    {
        m_filters.reserve(bankSize);
        for (std::size_t i = 0; i < bankSize; ++i)
        {
            m_filters.push_back(mel_filter(m_sampleFrequency));
            m_filters[i].create_filter(i, melFilterWidth, N);
        }
    }

    /**
     * Processes frame spectrum through all filters.
     *
     * @param frameSpectrum frame spectrum
     * @return vector of results (one value per each filter)
     */
    std::vector<double> mel_filter_bank::apply_all(const spectrum_type& frameSpectrum) const
    {
        std::vector<double> output(size(), 0.0);
        for (std::size_t i = 0; i < size(); ++i)
        {
            output[i] = m_filters[i].apply(frameSpectrum);
        }
        return output;
    }
}
