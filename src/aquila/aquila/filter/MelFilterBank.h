// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file MelFilterBank.h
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

#ifndef MELFILTERBANK_H
#define MELFILTERBANK_H

#include "../global.h"
#include "MelFilter.h"
#include <cstddef>
#include <vector>

namespace Aquila
{
    /**
     * A wrapper class for a vector of triangular filters.
     */
    class AQUILA_EXPORT mel_filter_bank
    {
    public:
        mel_filter_bank(FrequencyType sampleFrequency, std::size_t length,
                      FrequencyType melFilterWidth = 200.0,
                      std::size_t bankSize = 24);

        std::vector<double> apply_all(const spectrum_type &frameSpectrum) const;

        /**
         * Returns sample frequency of all filters.
         *
         * @return sample frequency in Hz
         */
        FrequencyType get_sample_frequency() const { return m_sampleFrequency; }

        /**
         * Returns spectrum size of any filter spectra.
         *
         * @return spectrum size
         */
        std::size_t get_spectrum_length() const { return N; }

        /**
         * Returns the number of filters in bank.
         *
         * @return number of filters
         */
        std::size_t size() const { return m_filters.size(); }

    private:
        /**
         * Vector of Mel filters.
         */
        std::vector<mel_filter> m_filters;

        /**
         * Sample frequency of the filtered signal.
         */
        FrequencyType m_sampleFrequency;

        /**
         * Filter spectrum size (equal to zero-padded length of signal frame).
         */
        std::size_t N;
    };
}
#endif // MELFILTERBANK_H
