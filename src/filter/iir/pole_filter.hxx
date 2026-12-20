// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

///
/// @file pole_filter.hxx
/// @author BA7LYA (1042140025@qq.com)
/// @brief
/// @version 0.1
/// @date 2026-06-10
/// @copyright Copyright (c) 2026
///

#pragma once

#include <iostream> // purely for debugging...

#include "cascade.hxx"
#include "common.hxx"
#include "math_supplement.hxx"
#include "state.hxx"

namespace Iir {

///
/// Base for filters designed via algorithmic placement of poles and zeros.
///
/// Typically, the filter is first designed as a half-band low pass or low shelf analog filter
/// (s-plane). Then, using a transformation such as the ones from Constantinides, the poles and
/// zeros of the analog filter are calculated in the z-plane.
///

///
/// Factored implementations to reduce template instantiations
///
class IIR_EXPORT pole_filter_base2 : public cascade {
public:
    // This gets the poles/zeros directly from the digital prototype. It is used to double check the
    // correctness of the recovery of pole/zeros from biquad coefficients.
    //
    // It can also be used to accelerate the interpolation of pole/zeros for parameter modulation,
    // since a pole filter already has them calculated

    pole_filter_base2() = default;

    std::vector<pole_zero_pair> get_pole_zeros() const {
        std::vector<pole_zero_pair> vpz;
        const int pairs = (m_digitalProto.get_num_poles() + 1) / 2;
        for (int i = 0; i < pairs; ++i) { vpz.push_back(m_digitalProto[i]); }
        return vpz;
    }

protected:
    layout_base m_digitalProto = {};
};

///
/// Serves a container to hold the analog prototype and the digital pole/zero layout.
///
template<class AnalogPrototype>
class pole_filter_base : public pole_filter_base2 {
protected:
    void set_prototype_storage(const layout_base& analogStorage, const layout_base& digitalStorage) {
        m_analogProto.set_storage(analogStorage);
        m_digitalProto = digitalStorage;
    }

protected:
    AnalogPrototype m_analogProto = {};
};

///
/// Storage for pole filters
///
template<class BaseClass, class StateType, int MaxAnalogPoles, int MaxDigitalPoles = MaxAnalogPoles>
struct pole_filter
    : BaseClass
    , cascade_stages<(MaxDigitalPoles + 1) / 2, StateType> {
public:
    pole_filter() {
        // This glues together the factored base classes with the templatized storage classes.
        BaseClass::set_cascade_storage(this->get_cascade_storage());
        BaseClass::set_prototype_storage(m_analogStorage, m_digitalStorage);
        cascade_stages<(MaxDigitalPoles + 1) / 2, StateType>::reset();
    }

    pole_filter(const pole_filter&) = default;

    pole_filter& operator=(const pole_filter&) {
        // Reset the filter state when copied for now
        cascade_stages<(MaxDigitalPoles + 1) / 2, StateType>::reset();
        return *this;
    }

private:
    layout<MaxAnalogPoles> m_analogStorage = {};
    layout<MaxDigitalPoles> m_digitalStorage = {};
};

///
/// s-plane to z-plane transforms
///
/// For pole filters, an analog prototype is created via placement of poles and zeros in the
/// s-plane. The analog prototype is either a halfband low pass or a halfband low shelf. The poles,
/// zeros, and normalization parameters are transformed into the z-plane using variants of the
/// bilinear transformation.
///

///
/// low pass to low pass
///
class IIR_EXPORT low_pass_transform {
public:
    low_pass_transform(double fc, layout_base& digital, const layout_base& analog);

private:
    complex_t transform(complex_t c);

    double f = 0.0;
};

///
/// low pass to high pass
///
class IIR_EXPORT high_pass_transform {
public:
    high_pass_transform(double fc, layout_base& digital, const layout_base& analog);

private:
    complex_t transform(complex_t c);

    double f = 0.0;
};

///
/// low pass to band pass transform
///
class IIR_EXPORT band_pass_transform {
public:
    band_pass_transform(double fc, double fw, layout_base& digital, const layout_base& analog);

private:
    complex_pair transform(complex_t c);

    double wc = 0.0;
    double wc2 = 0.0;
    double a = 0.0;
    double b = 0.0;
    double a2 = 0.0;
    double b2 = 0.0;
    double ab = 0.0;
    double ab_2 = 0.0;
};

///
/// low pass to band stop transform
///
class IIR_EXPORT band_stop_transform {
public:
    band_stop_transform(double fc, double fw, layout_base& digital, const layout_base& analog);

private:
    complex_pair transform(complex_t c);

    double wc = 0.0;
    double wc2 = 0.0;
    double a = 0.0;
    double b = 0.0;
    double a2 = 0.0;
    double b2 = 0.0;
};

} // namespace Iir
