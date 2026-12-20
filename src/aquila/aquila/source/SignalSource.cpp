// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file SignalSource.cpp
 *
 * A base signal source class.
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

#include "SignalSource.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>


namespace Aquila
{
    /**
     * Add a constant value to each sample.
     *
     * @param x value to add
     * @return updated source
     */
    signal_source& signal_source::operator+=(SampleType x)
    {
        std::transform(
            std::begin(m_data),
            std::end(m_data),
            std::begin(m_data),
            [x] (SampleType y) { return x + y; }
        );
        return *this;
    }

    /**
     * Per-sample addition of other signal source.
     *
     * @param rhs source on the right-hand side of the operator
     * @return sum of two sources
     */
    signal_source& signal_source::operator+=(const signal_source& rhs)
    {
        std::transform(
            std::begin(m_data),
            std::end(m_data),
            std::begin(rhs.m_data),
            std::begin(m_data),
            [] (SampleType x, SampleType y) { return x + y; }
        );
        return *this;
    }

    /**
     * Multiply each sample by a constant value.
     *
     * @param x multiplier
     * @return updated source
     */
    signal_source& signal_source::operator*=(SampleType x)
    {
        std::transform(
            std::begin(m_data),
            std::end(m_data),
            std::begin(m_data),
            [x] (SampleType y) { return x * y; }
        );
        return *this;
    }

    /**
     * Per-sample multiplication with other signal source.
     *
     * @param rhs source on the right-hand side of the operator
     * @return product of two sources
     */
    signal_source& signal_source::operator*=(const signal_source& rhs)
    {
        std::transform(
            std::begin(m_data),
            std::end(m_data),
            std::begin(rhs.m_data),
            std::begin(m_data),
            [] (SampleType x, SampleType y) { return x * y; }
        );
        return *this;
    }

    signal_source operator+(const signal_source& lhs, SampleType x)
    {
        signal_source result(lhs);
        return result += x;
    }

    signal_source operator+(signal_source&& lhs, SampleType x)
    {
        lhs += x;
        return std::move(lhs);
    }

    signal_source operator+(SampleType x, const signal_source& rhs)
    {
        signal_source result(rhs);
        return result += x;
    }

    signal_source operator+(SampleType x, signal_source&& rhs)
    {
        rhs += x;
        return std::move(rhs);
    }

    signal_source operator+(const signal_source& lhs, const signal_source& rhs)
    {
        signal_source result(lhs);
        return result += rhs;
    }

    signal_source operator+(signal_source&& lhs, const signal_source& rhs)
    {
        lhs += rhs;
        return std::move(lhs);
    }

    signal_source operator+(const signal_source& lhs, signal_source&& rhs)
    {
        rhs += lhs;
        return std::move(rhs);
    }

    signal_source operator*(const signal_source& lhs, SampleType x)
    {
        signal_source result(lhs);
        return result *= x;
    }

    signal_source operator*(signal_source&& lhs, SampleType x)
    {
        lhs *= x;
        return std::move(lhs);
    }

    signal_source operator*(SampleType x, const signal_source& rhs)
    {
        signal_source result(rhs);
        return result *= x;
    }

    signal_source operator*(SampleType x, signal_source&& rhs)
    {
        rhs *= x;
        return std::move(rhs);
    }

    signal_source operator*(const signal_source& lhs, const signal_source& rhs)
    {
        signal_source result(lhs);
        return result *= rhs;
    }

    signal_source operator*(signal_source&& lhs, const signal_source& rhs)
    {
        lhs *= rhs;
        return std::move(lhs);
    }

    signal_source operator*(const signal_source& lhs, signal_source&& rhs)
    {
        rhs *= lhs;
        return std::move(rhs);
    }

    /**
     * Calculates mean value of the signal.
     *
     * @param source signal source
     * @return signal mean
     */
    double mean(const signal_source& source)
    {
        double sum = std::accumulate(std::begin(source), std::end(source), 0.0);
        return sum / source.get_samples_count();
    }

    /**
     * Calculates energy of the signal.
     *
     * @param source signal source
     * @return signal energy
     */
    double energy(const signal_source& source)
    {
        return std::accumulate(
            std::begin(source),
            std::end(source),
            0.0,
            [] (double acc, SampleType value) {
                return acc + value * value;
            }
        );
    }

    /**
     * Calculates power of the signal.
     *
     * @param source signal source
     * @return signal power
     */
    double power(const signal_source& source)
    {
        return energy(source) / source.get_samples_count();
    }

    /**
     * Calculates Euclidean (L2) norm of the signal.
     *
     * @param source signal source
     * @return norm
     */
    double norm(const signal_source& source)
    {
        return std::sqrt(energy(source));
    }

    /**
     * Calculates root mean square level of the signal.
     *
     * @param source signal source
     * @return RMS level
     */
    double rms(const signal_source& source)
    {
        return std::sqrt(power(source));
    }
}
