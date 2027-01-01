// Copyright (c) 2026 atsb
//
// SPDX-License-Identifier: GPL-3.0-or-later
//
// This file is part of Umoria.
//
// Umoria is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// Umoria is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with Umoria. If not, see <https://www.gnu.org/licenses/>.
//
// Portable VAX F_FLOAT (32-bit single-precision floating point) implementation.
// See vax_ffloat.h.

#include "vax_ffloat.h"

#include <cmath>
#include <stdexcept>

namespace {
constexpr uint32_t VAX_SIGN_MASK = 0x80000000u;
constexpr uint32_t VAX_EXP_MASK = 0x7F800000u;
constexpr uint32_t VAX_FRAC_MASK = 0x007FFFFFu;
constexpr uint32_t VAX_HIDDEN_BIT = 0x00800000u;
constexpr int32_t VAX_EXP_BIAS = 128;

inline uint32_t getSign(uint32_t bits) noexcept {
    return bits & VAX_SIGN_MASK;
}

inline int32_t getExp(uint32_t bits) noexcept {
    return (int32_t) ((bits & VAX_EXP_MASK) >> 23);
}

inline uint32_t getMantissa(uint32_t bits) noexcept {
    return (bits & VAX_FRAC_MASK) | VAX_HIDDEN_BIT;
}

inline int clz64(uint64_t v) noexcept {
    int n = 0;
    for (int i = 63; i >= 0; i--) {
        if (((v >> i) & 1ull) != 0) {
            return n;
        }
        n++;
    }
    return 64;
}
} // namespace

VaxFFloat VaxFFloat::packRounded(uint32_t sign, int32_t exp, uint64_t mant, int shift_to_24) {
    if (mant == 0) {
        return VaxFFloat();
    }

    // bit 23 (0x800000) is the leading 1 after shifting shift_to_24.
    if (shift_to_24 > 0) {
        if (shift_to_24 < 64) {
            mant += (1ull << (shift_to_24 - 1));
            mant >>= shift_to_24;
        } else {
            mant = 0;
        }
    } else if (shift_to_24 < 0) {
        mant <<= (-shift_to_24);
    }

    if (mant == 0) {
        return VaxFFloat();
    }

    while (mant >= (1ull << 24)) {
        mant >>= 1;
        exp++;
    }
    while (mant < VAX_HIDDEN_BIT) {
        mant <<= 1;
        exp--;
    }

    // VAX arithmetic signals exceptions instead of saturating.
    if (exp <= 0) {
        throw std::underflow_error("VAX F_FLOAT underflow");
    }
    if (exp > 255) {
        throw std::overflow_error("VAX F_FLOAT overflow");
    }

    uint32_t bits = sign | ((uint32_t) exp << 23) | ((uint32_t) mant & VAX_FRAC_MASK);
    return fromRawBits(bits);
}

VaxFFloat::VaxFFloat(int32_t value) : bits_(0) {
    if (value == 0) {
        return;
    }

    uint32_t sign = 0;
    uint64_t mag;
    if (value < 0) {
        sign = VAX_SIGN_MASK;
        mag = (uint64_t) (-(int64_t) value);
    } else {
        mag = (uint64_t) value;
    }

    int msb = 63 - clz64(mag);
    int32_t exp = msb + 1 + VAX_EXP_BIAS;
    int shift = msb - 23;
    *this = packRounded(sign, exp, mag, shift);
}

VaxFFloat::VaxFFloat(uint32_t value) : bits_(0) {
    if (value == 0) {
        return;
    }

    uint64_t mag = (uint64_t) value;
    int msb = 63 - clz64(mag);
    int32_t exp = msb + 1 + VAX_EXP_BIAS;
    int shift = msb - 23;
    *this = packRounded(0, exp, mag, shift);
}

VaxFFloat::VaxFFloat(double value) : bits_(0) {
    if (std::fpclassify(value) == FP_ZERO) {
        return;
    }

    uint32_t sign = 0;
    if (std::signbit(value)) {
        sign = VAX_SIGN_MASK;
        value = -value;
    }

    if (!std::isfinite(value)) {
        throw std::domain_error("non-finite value cannot be represented as VAX F_FLOAT");
    }

    int exp2 = 0;
    double frac = std::frexp(value, &exp2); // frac in [0.5, 1.0), value = frac * 2^exp2
    int32_t vax_exp = exp2 + VAX_EXP_BIAS;

    // Scale frac to 25-bit integer (24 mantissa bits + 1 rounding bit)
    auto scaled = (uint64_t) (frac * 33554432.0); // 2^25
    *this = packRounded(sign, vax_exp, scaled, 1);
}

void VaxFFloat::validate() const {
    if (isReservedOperand()) {
        throw std::domain_error("reserved operand is not a VAX F_FLOAT number");
    }
}

double VaxFFloat::toDouble() const {
    validate();
    if (isZero()) {
        return 0.0;
    }

    int32_t exp2 = getExp(bits_) - VAX_EXP_BIAS;
    double frac = (double) getMantissa(bits_) / 16777216.0; // / 2^24, in [0.5, 1.0)
    double val = std::ldexp(frac, exp2);
    return isNegative() ? -val : val;
}

int32_t VaxFFloat::trunc() const {
    validate();
    if (isZero()) {
        return 0;
    }

    int32_t exp2 = getExp(bits_) - VAX_EXP_BIAS;
    if (exp2 <= 0) {
        return 0;
    }

    uint64_t mant = getMantissa(bits_);
    int32_t shift = 24 - exp2;
    uint64_t mag;
    if (shift >= 0) {
        mag = mant >> shift;
    } else if (-shift <= 8) {
        mag = mant << (-shift);
    } else {
        throw std::overflow_error("VAX F_FLOAT integer conversion overflow");
    }

    if (isNegative()) {
        if (mag >= 0x80000000ull) {
            return INT32_MIN;
        }
        return -(int32_t) mag;
    }
    if (mag > 0x7FFFFFFFull) {
        throw std::overflow_error("VAX F_FLOAT integer conversion overflow");
    }
    return (int32_t) mag;
}

int32_t VaxFFloat::round() const {
    validate();
    if (isZero()) {
        return 0;
    }

    int32_t exp2 = getExp(bits_) - VAX_EXP_BIAS;
    if (exp2 < 0) {
        return 0;
    }

    uint64_t mant = getMantissa(bits_);
    uint64_t mag;
    if (exp2 >= 24) {
        int32_t shift = exp2 - 24;
        if (shift > 8) {
            throw std::overflow_error("VAX F_FLOAT integer conversion overflow");
        }
        mag = mant << shift;
    } else {
        int32_t shift = 24 - exp2;
        mag = mant >> shift;
        uint64_t remainder = mant & ((1ull << shift) - 1ull);
        if (remainder >= (1ull << (shift - 1))) {
            mag++;
        }
    }

    if (isNegative()) {
        if (mag > 0x80000000ull) {
            throw std::overflow_error("VAX F_FLOAT integer conversion overflow");
        }
        return mag == 0x80000000ull ? INT32_MIN : -(int32_t) mag;
    }
    if (mag > 0x7FFFFFFFull) {
        throw std::overflow_error("VAX F_FLOAT integer conversion overflow");
    }
    return (int32_t) mag;
}

VaxFFloat VaxFFloat::operator-() const {
    validate();
    if (isZero()) {
        return VaxFFloat();
    }
    return fromRawBits(bits_ ^ VAX_SIGN_MASK);
}

VaxFFloat VaxFFloat::operator+(VaxFFloat rhs) const {
    validate();
    rhs.validate();
    if (isZero()) {
        return rhs;
    }
    if (rhs.isZero()) {
        return *this;
    }

    uint32_t s1 = getSign(bits_);
    uint32_t s2 = getSign(rhs.bits_);
    int32_t e1 = getExp(bits_);
    int32_t e2 = getExp(rhs.bits_);
    uint64_t m1 = getMantissa(bits_);
    uint64_t m2 = getMantissa(rhs.bits_);

    // Ensure operand 1 has the larger exponent (or larger mantissa on tie)
    if (e1 < e2 || (e1 == e2 && m1 < m2)) {
        uint32_t ts = s1;
        s1 = s2;
        s2 = ts;
        int32_t te = e1;
        e1 = e2;
        e2 = te;
        uint64_t tm = m1;
        m1 = m2;
        m2 = tm;
    }

    int32_t diff = e1 - e2;
    if (diff > 24) {
        return fromRawBits(s1 | ((uint32_t) e1 << 23) | (m1 & VAX_FRAC_MASK));
    }

    uint64_t aligned_m1 = m1 << diff;

    uint64_t res_m;
    if (s1 == s2) {
        res_m = aligned_m1 + m2;
    } else {
        res_m = aligned_m1 - m2;
    }

    if (res_m == 0) {
        return VaxFFloat();
    }

    int msb = 63 - clz64(res_m);
    int32_t res_e = e2 + (msb - 23);
    int shift = msb - 23;
    return packRounded(s1, res_e, res_m, shift);
}

VaxFFloat VaxFFloat::operator-(VaxFFloat rhs) const {
    return *this + (-rhs);
}

VaxFFloat VaxFFloat::operator*(VaxFFloat rhs) const {
    validate();
    rhs.validate();
    if (isZero() || rhs.isZero()) {
        return VaxFFloat();
    }

    uint32_t sign = getSign(bits_) ^ getSign(rhs.bits_);
    int32_t exp = getExp(bits_) + getExp(rhs.bits_) - VAX_EXP_BIAS;
    uint64_t prod = (uint64_t) getMantissa(bits_) * (uint64_t) getMantissa(rhs.bits_);

    // prod is in [2^46, 2^48). Leading bit is at 46 or 47.
    int msb = 63 - clz64(prod);
    exp += (msb - 47);
    int shift = msb - 23;
    return packRounded(sign, exp, prod, shift);
}

VaxFFloat VaxFFloat::operator/(VaxFFloat rhs) const {
    validate();
    rhs.validate();
    if (rhs.isZero()) {
        throw std::domain_error("VAX F_FLOAT division by zero");
    }
    if (isZero()) {
        return VaxFFloat();
    }

    uint32_t sign = getSign(bits_) ^ getSign(rhs.bits_);
    int32_t exp = getExp(bits_) - getExp(rhs.bits_) + VAX_EXP_BIAS;

    // Shift numerator left by 25 bits so quotient has at least 25 bits (24 + rounding bit)
    uint64_t num = (uint64_t) getMantissa(bits_) << 25;
    uint64_t den = (uint64_t) getMantissa(rhs.bits_);
    uint64_t quot = num / den;

    int msb = 63 - clz64(quot);
    exp += (msb - 24);
    int shift = msb - 23;
    return packRounded(sign, exp, quot, shift);
}

bool VaxFFloat::operator==(VaxFFloat rhs) const {
    validate();
    rhs.validate();
    if (isZero() && rhs.isZero()) {
        return true;
    }
    return bits_ == rhs.bits_;
}

bool VaxFFloat::operator<(VaxFFloat rhs) const {
    validate();
    rhs.validate();
    if (isZero() && rhs.isZero()) {
        return false;
    }
    bool neg1 = isNegative();
    bool neg2 = rhs.isNegative();
    if (neg1 != neg2) {
        return neg1;
    }
    if (neg1) {
        return (bits_ & ~VAX_SIGN_MASK) > (rhs.bits_ & ~VAX_SIGN_MASK);
    }
    return (bits_ & ~VAX_SIGN_MASK) < (rhs.bits_ & ~VAX_SIGN_MASK);
}

VaxFFloat VaxFFloat::abs(VaxFFloat x) {
    x.validate();
    if (x.isZero()) {
        return VaxFFloat();
    }
    return fromRawBits(x.bits_ & ~VAX_SIGN_MASK);
}

VaxFFloat VaxFFloat::sqrt(VaxFFloat x) {
    x.validate();
    if (x.isNegative()) {
        throw std::domain_error("VAX F_FLOAT square root of negative value");
    }
    if (x.isZero()) {
        return VaxFFloat();
    }

    int32_t exponent = getExp(x.bits_) - VAX_EXP_BIAS;
    VaxFFloat fraction = fromRawBits((x.bits_ & VAX_FRAC_MASK) | (VAX_EXP_BIAS << 23));
    int32_t estimate_exponent;
    VaxFFloat estimate_fraction;
    if (exponent % 2 == 0) {
        constexpr uint32_t slope = 0x4015F61Au;
        constexpr uint32_t intercept = 0x3FD74B23u;
        estimate_fraction = fromRawBits(slope) * fraction + fromRawBits(intercept);
        estimate_exponent = exponent / 2;
    } else {
        constexpr uint32_t slope = 0x405413CDu;
        constexpr uint32_t intercept = 0x3F983C49u;
        estimate_fraction = fromRawBits(slope) * (fraction / VaxFFloat(2)) + fromRawBits(intercept);
        estimate_exponent = (exponent + 1) / 2;
    }

    int32_t result_exponent = getExp(estimate_fraction.bits_) + estimate_exponent;
    if (result_exponent <= 0) {
        throw std::underflow_error("VAX F_FLOAT underflow");
    }
    if (result_exponent > 255) {
        throw std::overflow_error("VAX F_FLOAT overflow");
    }
    VaxFFloat estimate =
        fromRawBits((estimate_fraction.bits_ & ~VAX_EXP_MASK) | (static_cast<uint32_t>(result_exponent) << 23));
    const VaxFFloat half(0.5);

    for (int iteration = 0; iteration < 2; iteration++) {
        estimate = (estimate + x / estimate) * half;
    }
    return estimate;
}

VaxFFloat VaxFFloat::ln(VaxFFloat x) {
    x.validate();
    if (x.isZero() || x.isNegative()) {
        throw std::domain_error("VAX F_FLOAT natural logarithm domain error");
    }

    int32_t exponent = getExp(x.bits_) - VAX_EXP_BIAS;
    VaxFFloat fraction = fromRawBits((x.bits_ & VAX_FRAC_MASK) | (VAX_EXP_BIAS << 23));
    if (exponent >= 1) {
        exponent--;
        fraction *= VaxFFloat(2);
    }

    VaxFFloat one(1);
    VaxFFloat offset = fraction - one;
    VaxFFloat ln_fraction;
    if (abs(offset) < VaxFFloat(0.03125)) {
        VaxFFloat power = offset;
        ln_fraction = offset;
        for (int32_t denominator = 2; denominator <= 255; denominator++) {
            power *= offset;
            VaxFFloat term = power / VaxFFloat(denominator);
            VaxFFloat next = denominator % 2 == 0 ? ln_fraction - term : ln_fraction + term;
            if (next == ln_fraction) {
                break;
            }
            ln_fraction = next;
        }
    } else {
        VaxFFloat v = offset / (fraction + one);
        VaxFFloat v_squared = v * v;
        VaxFFloat term = v;
        VaxFFloat sum = v;
        for (int32_t denominator = 3; denominator <= 255; denominator += 2) {
            term *= v_squared;
            VaxFFloat next = sum + term / VaxFFloat(denominator);
            if (next == sum) {
                break;
            }
            sum = next;
        }
        ln_fraction = sum * VaxFFloat(2);
    }

    constexpr uint32_t ln_two_bits = 0x40317218u;
    return VaxFFloat(exponent) * fromRawBits(ln_two_bits) + ln_fraction;
}

VaxFFloat VaxFFloat::cos(VaxFFloat x) {
    x.validate();
    constexpr uint32_t pi_over_four_bits = 0x40490FDBu;
    const VaxFFloat pi_over_four = fromRawBits(pi_over_four_bits);
    if (x < VaxFFloat(0)) {
        x = -x;
    }

    int32_t quadrant = (x / pi_over_four).trunc();
    int32_t quadrant_mod_eight = quadrant % 8;
    VaxFFloat reduced;
    if (quadrant % 2 == 0) {
        reduced = x - VaxFFloat(quadrant) * pi_over_four;
    } else {
        reduced = VaxFFloat(quadrant + 1) * pi_over_four - x;
    }

    VaxFFloat reduced_squared = reduced * reduced;
    VaxFFloat sine_term = reduced;
    VaxFFloat sine = reduced;
    VaxFFloat cosine_term(1);
    VaxFFloat cosine(1);
    for (int32_t n = 1; n <= 32; n++) {
        sine_term = -(sine_term * reduced_squared) / VaxFFloat((2 * n) * (2 * n + 1));
        VaxFFloat next_sine = sine + sine_term;
        if (next_sine != sine) {
            sine = next_sine;
        }

        cosine_term = -(cosine_term * reduced_squared) / VaxFFloat((2 * n - 1) * (2 * n));
        VaxFFloat next_cosine = cosine + cosine_term;
        if (next_cosine == cosine && next_sine == sine) {
            break;
        }
        cosine = next_cosine;
    }

    switch (quadrant_mod_eight) {
        case 0:
        case 7:
            return cosine;
        case 1:
        case 6:
            return sine;
        case 2:
        case 5:
            return -sine;
        default:
            return -cosine;
    }
}
