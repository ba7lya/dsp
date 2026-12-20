// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

/*!
 * \file
 * \brief Definitions of interleaver classes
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

#ifndef INTERLEAVE_H
#define INTERLEAVE_H

#include <itpp/base/mat.h>
#include <itpp/base/random.h>
#include <itpp/base/sort.h>
#include <itpp/base/vec.h>
#include <itpp/itexports.h>

namespace ba7lya::dsp {

/*! \addtogroup interl
 */

/*! \ingroup interl
  \class Block_Interleaver comm/interleave.h
  \brief Block Interleaver Class.


 * Data is written row-wise and read column-wise when interleaving.
  <h3>Example of use:</h3>

 * \code
  BPSK bpsk;
  bvec bits = "0 1 1 0 0 0 1 1 1 1 0 0 1 0 0 1";
  vec symbols =
 * bpsk.modulate_bits(bits);

  Block_Interleaver<double> block_interleaver(4,4);
  vec
 * interleaved_symbols = block_interleaver.interleave(symbols);
  \endcode

*/
template<class T>
class block_interleaver {
public:
    //! Block_Interleaver constructor
    block_interleaver(void) {
        rows = 0;
        cols = 0;
    };

    //! Block_Interleaver constructor
    block_interleaver(int in_rows, int in_cols);
    //! Function for block interleaving. May add some zeros.
    vec<T> interleave(const vec<T>& input);
    //! Function for block interleaving. May add some zeros.
    void interleave(const vec<T>& input, vec<T>& output);
    //! Function for block deinterleaving. Removes additional zeros if \a keepzeros = 0.
    vec<T> deinterleave(const vec<T>& input, short keepzeros = 0);
    //! Function for block deinterleaving. Removes additional zeros if \a keepzeros = 0.
    void deinterleave(const vec<T>& input, vec<T>& output, short keepzeros = 0);

    //! Set the number of \a rows for block interleaving
    void set_rows(int in_rows) { rows = in_rows; };

    //! Set the number of \a columns for block interleaving
    void set_cols(int in_cols) { cols = in_cols; };

    //! Get the number of \a rows for block interleaving
    int get_rows(void) { return rows; };

    //! Get the number of \a columns for block interleaving
    int get_cols(void) { return cols; };

private:
    int rows, cols, input_length;
};

/*! \ingroup interl
  \class Cross_Interleaver comm/interleave.h
  \brief Cross Interleaver Class.


 * <h3> Example of use: </h3>
  \code
  BPSK bpsk;
  bvec bits = "0 1 1 0 0 0 1 1 1 1 0 0 1 0 0 1";

 * vec symbols = bpsk.modulate_bits(bits);

  Cross_Interleaver<double> cross_interleaver(4);
  vec
 * interleaved_symbols = cross_interleaver.interleave(symbols);
  \endcode

  <ul>
  <li> See S. B.
 * Wicker, "Error control systems for digital communications and storage,"
  Prentice Hall 1995, p.
 * 427 for details. </li>
  </ul>
*/
template<class T>
class cross_interleaver {
public:
    //! Cross_Interleaver constructor
    cross_interleaver(void) { order = 0; };

    //! Cross_Interleaver constructor
    cross_interleaver(int in_order);
    //! Function for cross interleaving. Adds some zeros.
    vec<T> interleave(const vec<T>& input);
    //! Function for cross interleaving. Adds some zeros.
    void interleave(const vec<T>& input, vec<T>& output);
    //! Function for cross deinterleaving. Removes aditional zeros if \a keepzeros = 0.
    vec<T> deinterleave(const vec<T>& input, short keepzeros = 0);
    //! Function for cross deinterleaving. Removes aditional zeros if \a keepzeros = 0.
    void deinterleave(const vec<T>& input, vec<T>& output, short keepzeros = 0);
    //! Set the \a order of the Cross Interleaver
    void set_order(int in_order);

    //! Get the \a order of the Cross Interleaver
    int get_order(void) { return order; };

private:
    int order;
    int input_length;
    Mat<T> inter_matrix;
    vec<T> tempvec, zerostemp;
};

/*! \ingroup interl
  \class Sequence_Interleaver comm/interleave.h
  \brief Sequence Interleaver
 * Class

  <h3> Example of use: </h3>
  \code
  BPSK bpsk;
  bvec bits = "0 1 1 0 0 0 1 1 1 1 0 0 1
 * 0 0 1";
  vec symbols = bpsk.modulate_bits(bits);

  Sequence_Interleaver<double>
 * sequence_interleaver(16);
  sequence_interleaver.randomize_interleaver_sequence();
  vec
 * interleaved_symbols = sequence_snterleaver.interleave(symbols);
  \endcode

*/
template<class T>
class sequence_interleaver {
public:
    //! Sequence_Interleaver constructor.
    sequence_interleaver(void) { interleaver_depth = 0; };

    /*!
    \brief Sequence_Interleaver constructor.

    Chooses a random sequence of length \a
     * in_interleaver_depth for interleaving.
  */
    sequence_interleaver(int in_interleaver_depth);
    /*!
    \brief Sequence_Interleaver constructor.

    Uses the \a in_interleaver_sequence for
     * interleaving.
  */
    sequence_interleaver(ivec in_interleaver_sequence);
    //! Function for sequence interleaving. May add some zeros.
    vec<T> interleave(const vec<T>& input);
    //! Function for sequence interleaving. May add some zeros.
    void interleave(const vec<T>& input, vec<T>& output);
    //! Function for sequence deinterleaving. Removes additional zeros if \a keepzeros = 0.
    vec<T> deinterleave(const vec<T>& input, short keepzeros = 0);
    //! Function for sequence deinterleaving. Removes additional zeros if \a keepzeros = 0.
    void deinterleave(const vec<T>& input, vec<T>& output, short keepzeros = 0);
    //! Generate a new random sequence for interleaving.
    void randomize_interleaver_sequence();
    //! Returns the interleaver sequence presently used.
    ivec get_interleaver_sequence();
    //! Set the interleaver sequence to be used.
    void set_interleaver_sequence(ivec in_interleaver_sequence);

    //! Set the length of the interleaver sequence to be used.
    void set_interleaver_depth(int in_interleaver_depth) {
        interleaver_depth = in_interleaver_depth;
    };

    //! Get the length of the interleaver sequence presently used.
    int get_interleaver_depth(void) { return interleaver_depth; };

private:
    ivec interleaver_sequence;
    int interleaver_depth, input_length;
};

//-----------------------------------------------------------------------------
// Implementation of templated members starts here
//-----------------------------------------------------------------------------

//-------------------------- Block Interleaver ---------------------------------

template<class T>
block_interleaver<T>::block_interleaver(int in_rows, int in_cols) {
    rows = in_rows;
    cols = in_cols;
    input_length = 0;
}

template<class T>
void block_interleaver<T>::interleave(const vec<T>& input, vec<T>& output) {
    input_length = input.length();
    int steps = (int)std::ceil(double(input_length) / double(rows * cols));
    int output_length = steps * rows * cols;
    output.set_length(output_length, false);
    int s, r, c;

    if (input_length == output_length) {
        // Block interleaver loop: All steps.
        for (s = 0; s < steps; s++) {
            for (c = 0; c < cols; c++) {
                for (r = 0; r < rows; r++) {
                    output(s * rows * cols + r * cols + c) = input(s * rows * cols + c * rows + r);
                }
            }
        }
    }
    else {
        // Block interleaver loop: All, but the last, steps.
        for (s = 0; s < steps - 1; s++) {
            for (c = 0; c < cols; c++) {
                for (r = 0; r < rows; r++) {
                    output(s * rows * cols + r * cols + c) = input(s * rows * cols + c * rows + r);
                }
            }
        }
        // The last step.
        vec<T> zerovect(output_length - input_length);
        zerovect.clear();
        vec<T> temp_last_input = concat(input.right(rows * cols - zerovect.length()), zerovect);
        for (c = 0; c < cols; c++) {
            for (r = 0; r < rows; r++) {
                output((steps - 1) * rows * cols + r * cols + c) = temp_last_input(c * rows + r);
            }
        }
    }
}

template<class T>
vec<T> block_interleaver<T>::interleave(const vec<T>& input) {
    vec<T> output;
    interleave(input, output);
    return output;
}

template<class T>
void block_interleaver<T>::deinterleave(const vec<T>& input, vec<T>& output, short keepzeros) {
    int thisinput_length = input.length();
    int steps = (int)std::ceil(double(thisinput_length) / double(rows * cols));
    int output_length = steps * rows * cols;
    output.set_size(output_length, false);
    int s, r, c;

    if (thisinput_length == output_length) {
        // Block deinterleaver loop: All, but the last, steps.
        for (s = 0; s < steps; s++) {
            for (r = 0; r < rows; r++) {
                for (c = 0; c < cols; c++) {
                    output(s * rows * cols + c * rows + r) = input(s * rows * cols + r * cols + c);
                }
            }
        }
    }
    else {
        // Block deinterleaver loop: All, but the last, steps.
        for (s = 0; s < steps - 1; s++) {
            for (r = 0; r < rows; r++) {
                for (c = 0; c < cols; c++) {
                    output(s * rows * cols + c * rows + r) = input(s * rows * cols + r * cols + c);
                }
            }
        }
        // The last step.
        vec<T> zerovect(output_length - thisinput_length);
        zerovect.clear();
        vec<T> temp_last_input = concat(input.right(rows * cols - zerovect.length()), zerovect);
        for (r = 0; r < rows; r++) {
            for (c = 0; c < cols; c++) {
                output((steps - 1) * rows * cols + c * rows + r) = temp_last_input(r * cols + c);
            }
        }
    }
    if (keepzeros == 0) { output.set_size(input_length, true); }
}

template<class T>
vec<T> block_interleaver<T>::deinterleave(const vec<T>& input, short keepzeros) {
    vec<T> output;
    deinterleave(input, output, keepzeros);
    return output;
}

//---------------------------- Cross Interleaver ---------------------------

template<class T>
cross_interleaver<T>::cross_interleaver(int in_order) {
    order = in_order;
    input_length = 0;
    inter_matrix.set_size(order, order, false);
    tempvec.set_size(order, false);
    zerostemp.set_size(order, false);
}

template<class T>
void cross_interleaver<T>::interleave(const vec<T>& input, vec<T>& output) {
    input_length = input.length();
    int steps = (int)std::ceil(float(input_length) / order) + order;
    int output_length = steps * order;
    output.set_length(output_length, false);
    int i, r, c;

    inter_matrix.clear();
    zerostemp.clear();

    // Cross interleaver loop:
    for (i = 0; i < steps; i++) {
        // Shift the matrix to the right:
        for (c = order - 1; c > 0; c--) { inter_matrix.set_col(c, inter_matrix.get_col(c - 1)); }

        // Write the new data to the matrix
        if ((i * order + order) < input_length) { tempvec = input.mid(i * order, order); }
        else if ((i * order) < input_length) {
            tempvec = concat(
                input.right(input_length - i * order),
                zerostemp.left(order - (input_length - i * order))
            );
        }
        else { tempvec.clear(); }
        inter_matrix.set_col(0, tempvec);

        // Read the matrix diagonal-wise:
        for (r = 0; r < order; r++) { output(i * order + r) = inter_matrix(r, r); }
    }
}

template<class T>
vec<T> cross_interleaver<T>::interleave(const vec<T>& input) {
    vec<T> output;
    interleave(input, output);
    return output;
}

template<class T>
void cross_interleaver<T>::deinterleave(const vec<T>& input, vec<T>& output, short keepzeros) {
    int thisinput_length = input.length();
    int steps = (int)std::ceil(float(thisinput_length) / order) + order;
    int output_length = steps * order;
    output.set_size(output_length, false);
    int i, r, c;

    inter_matrix.clear();
    zerostemp.clear();

    // Cross interleaver loop:
    for (i = 0; i < steps; i++) {
        // Shift the matrix to the right:
        for (c = order - 1; c > 0; c--) { inter_matrix.set_col(c, inter_matrix.get_col(c - 1)); }

        // Write the new data to the matrix
        if ((i * order + order) < thisinput_length) { tempvec = input.mid(i * order, order); }
        else if ((i * order) < thisinput_length) {
            tempvec = concat(
                input.right(thisinput_length - i * order),
                zerostemp.left(order - (thisinput_length - i * order))
            );
        }
        else { tempvec.clear(); }
        inter_matrix.set_col(0, tempvec);

        // Read the matrix diagonal-wise:
        for (r = 0; r < order; r++) { output(i * order + r) = inter_matrix(r, order - 1 - r); }
    }
    if (keepzeros == 0) {
        output = output.mid(round_i(std::pow(double(order), 2)) - order, input_length);
    }
}

template<class T>
vec<T> cross_interleaver<T>::deinterleave(const vec<T>& input, short keepzeros) {
    vec<T> output;
    deinterleave(input, output, keepzeros);
    return output;
}

template<class T>
void cross_interleaver<T>::set_order(int in_order) {
    order = in_order;
    input_length = 0;
    inter_matrix.set_size(order, order, false);
    tempvec.set_size(order, false);
    zerostemp.set_size(order, false);
}

//------------------- Sequence Interleaver --------------------------------

template<class T>
sequence_interleaver<T>::sequence_interleaver(int in_interleaver_depth) {
    interleaver_depth = in_interleaver_depth;
    interleaver_sequence = sort_index(randu(in_interleaver_depth));
    input_length = 0;
}

template<class T>
sequence_interleaver<T>::sequence_interleaver(ivec in_interleaver_sequence) {
    interleaver_depth = in_interleaver_sequence.length();
    interleaver_sequence = in_interleaver_sequence;
    input_length = 0;
}

template<class T>
void sequence_interleaver<T>::interleave(const vec<T>& input, vec<T>& output) {
    input_length = input.length();
    int steps = (int)std::ceil(double(input_length) / double(interleaver_depth));
    int output_length = steps * interleaver_depth;
    output.set_size(output_length, false);
    int s, i;

    if (input_length == output_length) {
        // Sequence interleaver loop: All steps.
        for (s = 0; s < steps; s++) {
            for (i = 0; i < interleaver_depth; i++) {
                output(s * interleaver_depth + i)
                    = input(s * interleaver_depth + interleaver_sequence(i));
            }
        }
    }
    else {
        // Sequence interleaver loop: All, but the last, steps.
        for (s = 0; s < steps - 1; s++) {
            for (i = 0; i < interleaver_depth; i++) {
                output(s * interleaver_depth + i)
                    = input(s * interleaver_depth + interleaver_sequence(i));
            }
        }
        // The last step.
        vec<T> zerovect(output_length - input_length);
        zerovect.clear();
        vec<T> temp_last_input
            = concat(input.right(interleaver_depth - zerovect.length()), zerovect);
        for (i = 0; i < interleaver_depth; i++) {
            output((steps - 1) * interleaver_depth + i) = temp_last_input(interleaver_sequence(i));
        }
    }
}

template<class T>
vec<T> sequence_interleaver<T>::interleave(const vec<T>& input) {
    vec<T> output;
    interleave(input, output);
    return output;
}

template<class T>
void sequence_interleaver<T>::deinterleave(const vec<T>& input, vec<T>& output, short keepzeros) {
    int thisinput_length = input.length();
    int steps = (int)std::ceil(double(thisinput_length) / double(interleaver_depth));
    int output_length = steps * interleaver_depth;
    output.set_length(output_length, false);
    int s, i;

    if (thisinput_length == output_length) {
        // Sequence interleaver loop: All steps.
        for (s = 0; s < steps; s++) {
            for (i = 0; i < interleaver_depth; i++) {
                output(s * interleaver_depth + interleaver_sequence(i))
                    = input(s * interleaver_depth + i);
            }
        }
    }
    else {
        // Sequence interleaver loop: All, but the last, steps.
        for (s = 0; s < steps - 1; s++) {
            for (i = 0; i < interleaver_depth; i++) {
                output(s * interleaver_depth + interleaver_sequence(i))
                    = input(s * interleaver_depth + i);
            }
        }
        // The last step.
        vec<T> zerovect(output_length - thisinput_length);
        zerovect.clear();
        vec<T> temp_last_input
            = concat(input.right(interleaver_depth - zerovect.length()), zerovect);
        for (i = 0; i < interleaver_depth; i++) {
            output((steps - 1) * interleaver_depth + interleaver_sequence(i)) = temp_last_input(i);
        }
        if (keepzeros == 0) { output.set_size(input_length, true); }
    }
}

template<class T>
vec<T> sequence_interleaver<T>::deinterleave(const vec<T>& input, short keepzeros) {
    vec<T> output;
    deinterleave(input, output, keepzeros);
    return output;
}

template<class T>
void sequence_interleaver<T>::randomize_interleaver_sequence() {
    interleaver_sequence = sort_index(randu(interleaver_depth));
}

template<class T>
ivec sequence_interleaver<T>::get_interleaver_sequence() {
    return interleaver_sequence;
}

template<class T>
void sequence_interleaver<T>::set_interleaver_sequence(ivec in_interleaver_sequence) {
    interleaver_sequence = in_interleaver_sequence;
    interleaver_depth = interleaver_sequence.size();
}

//! \cond

// ----------------------------------------------------------------------
// Instantiations
// ----------------------------------------------------------------------

ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT block_interleaver<double>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT block_interleaver<short>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT block_interleaver<int>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT block_interleaver<std::complex<double>>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT block_interleaver<bin>;

ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT cross_interleaver<double>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT cross_interleaver<short>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT cross_interleaver<int>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT cross_interleaver<std::complex<double>>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT cross_interleaver<bin>;

ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT sequence_interleaver<double>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT sequence_interleaver<short>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT sequence_interleaver<int>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT sequence_interleaver<std::complex<double>>;
ITPP_EXPORT_TEMPLATE template class ITPP_EXPORT sequence_interleaver<bin>;

//! \endcond

} // namespace ba7lya::dsp

#endif // #ifndef INTERLEAVE_H
