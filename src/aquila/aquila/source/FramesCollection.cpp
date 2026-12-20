// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/**
 * @file FramesCollection.cpp
 *
 * A lightweight wrapper for a vector of Frames.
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

#include "FramesCollection.h"
#include "SignalSource.h"

namespace Aquila
{
    /**
     * Creates an empty frames collection.
     */
    frames_collection::frames_collection():
        m_frames(), m_samplesPerFrame(0)
    {
    }

    /**
     * Creates a collection and creates frames from the source.
     *
     * @param source a reference to source object
     * @param samplesPerFrame how many samples will each frame hold
     * @param samplesPerOverlap how many samples are common to adjacent frames
     */
    frames_collection::frames_collection(const signal_source& source,
                                       unsigned int samplesPerFrame,
                                       unsigned int samplesPerOverlap):
        m_frames(), m_samplesPerFrame(0)
    {
        divide_frames(source, samplesPerFrame, samplesPerOverlap);
    }

    /**
     * Destroys the collection, clearing the container.
     */
    frames_collection::~frames_collection()
    {
        clear();
    }

    /**
     * Creates a collection when duration of each frame is known.
     *
     * @param source a reference to source object
     * @param frameDuration frame duration in milliseconds
     * @param overlap overlap as a fraction of frame length (0.0 - 1.0)
     */
    frames_collection frames_collection::create_from_duration(
        const signal_source &source, double frameDuration, double overlap)
    {
        unsigned int samplesPerFrame = static_cast<unsigned int>(
            source.get_sample_frequency() * frameDuration / 1000.0
        );
        unsigned int samplesPerOverlap = static_cast<unsigned int>(
            samplesPerFrame * overlap
        );
        return frames_collection(source, samplesPerFrame, samplesPerOverlap);
    }

    /**
     * Performs the actual frame division.
     *
     * Frames are only "pointing" to the original source. There is no copying
     * of sample data. Each frame can be considered as a standalone fragment
     * of the source data.
     *
     * @param source a reference to source object
     * @param samplesPerFrame how many samples will each frame hold
     * @param samplesPerOverlap how many samples are common to adjacent frames
     */
    void frames_collection::divide_frames(const signal_source& source,
                                        unsigned int samplesPerFrame,
                                        unsigned int samplesPerOverlap)
    {
        if (samplesPerFrame == 0)
        {
            return;
        }
        m_samplesPerFrame = samplesPerFrame;
        const std::size_t sourceSize = source.get_samples_count();
        const unsigned int nonOverlapped = samplesPerFrame - samplesPerOverlap;
        const unsigned int framesCount = sourceSize / nonOverlapped;

        m_frames.reserve(framesCount);
        unsigned int indexBegin = 0, indexEnd = 0;
        for (std::size_t i = 0; i < framesCount; ++i)
        {
            // calculate each frame boundaries
            // when frame end exceeds source size, break out
            indexBegin = i * nonOverlapped;
            indexEnd = indexBegin + samplesPerFrame;
            if (indexEnd <= sourceSize)
                m_frames.push_back(frame(source, indexBegin, indexEnd));
            else
                break;
        }
    }

    /**
     * Deletes all contained frames and clears the collection.
     */
    void frames_collection::clear()
    {
        m_frames.clear();
    }
}
