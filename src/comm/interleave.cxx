// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Implementation of interleaver classes
 * \author Pal Frenger
 *
 *
 * -------------------------------------------------------------------------
 *
 * Copyright (C)
 * 1995-2010  (see AUTHORS file for a list of contributors)
 *
 * This file is part of IT++ - a C++
 * library of mathematical, signal
 * processing, speech processing, and communications classes and
 * functions.
 *
 * IT++ is free software: you can redistribute it and/or modify it under the
 *
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either
 * version 3 of the License, or (at your option) any
 * later version.
 *
 * IT++ is distributed in
 * the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more
 * details.
 *
 * You should have received a copy of the GNU General Public License
 * along
 * with IT++.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * -------------------------------------------------------------------------
 */

#include <itpp/comm/interleave.h>

namespace ba7lya::dsp {

// ----------------------------------------------------------------------
// Instantiations
// ----------------------------------------------------------------------

template class ITPP_EXPORT block_interleaver<double>;
template class ITPP_EXPORT block_interleaver<short>;
template class ITPP_EXPORT block_interleaver<int>;
template class ITPP_EXPORT block_interleaver<std::complex<double>>;
template class ITPP_EXPORT block_interleaver<bin>;

template class ITPP_EXPORT cross_interleaver<double>;
template class ITPP_EXPORT cross_interleaver<short>;
template class ITPP_EXPORT cross_interleaver<int>;
template class ITPP_EXPORT cross_interleaver<std::complex<double>>;
template class ITPP_EXPORT cross_interleaver<bin>;

template class ITPP_EXPORT sequence_interleaver<double>;
template class ITPP_EXPORT sequence_interleaver<short>;
template class ITPP_EXPORT sequence_interleaver<int>;
template class ITPP_EXPORT sequence_interleaver<std::complex<double>>;
template class ITPP_EXPORT sequence_interleaver<bin>;

//! \endcond

} // namespace ba7lya::dsp
