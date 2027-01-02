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
// Why this exists:
// When Umoria was originally ported from VMS Pascal to C in 1987, the VAX
// F_FLOAT arithmetic used by the supplied VMS Moria 4.50 source was not
// preserved. This type restores the original REAL values and per-operation
// rounding in experience, HP/mana, regeneration, and store calculations.
//
// This portable C++ implementation uses DEC VAX F_FLOAT values and rounds
// each arithmetic result to 24 significant bits.

#pragma once

#include <cstdint>

class VaxFFloat {
  public:
    constexpr VaxFFloat() noexcept : bits_(0) {
    }

    // conversions allow natural expressions alongside int/double literals
    VaxFFloat(int32_t value);
    VaxFFloat(uint32_t value);
    VaxFFloat(double value);

    // directly from raw F_FLOAT bit pattern:
    // bit 31 = sign, bits 30..23 = biased exponent (bias 128), bits 22..0 = fraction
    static constexpr VaxFFloat fromRawBits(uint32_t bits) noexcept {
        return VaxFFloat(bits, RawTag{});
    }

    constexpr uint32_t rawBits() const noexcept {
        return bits_;
    }
    constexpr bool isZero() const noexcept {
        return bits_ == 0;
    }
    constexpr bool isNegative() const noexcept {
        return (bits_ & 0x80000000u) != 0;
    }
    constexpr bool isReservedOperand() const noexcept {
        return (bits_ & 0x7F800000u) == 0 && bits_ != 0;
    }

    // Conversions
    double toDouble() const;
    int32_t trunc() const; // Pascal trunc(): round toward zero
    int32_t round() const; // Pascal round(): round to nearest, ties away from zero

    // Unary operators
    VaxFFloat operator-() const;
    VaxFFloat operator+() const noexcept {
        return *this;
    }

    // Arithmetic operators (VAX F_FLOAT rounded)
    VaxFFloat operator+(VaxFFloat rhs) const;
    VaxFFloat operator-(VaxFFloat rhs) const;
    VaxFFloat operator*(VaxFFloat rhs) const;
    VaxFFloat operator/(VaxFFloat rhs) const;

    VaxFFloat &operator+=(VaxFFloat rhs) {
        *this = *this + rhs;
        return *this;
    }
    VaxFFloat &operator-=(VaxFFloat rhs) {
        *this = *this - rhs;
        return *this;
    }
    VaxFFloat &operator*=(VaxFFloat rhs) {
        *this = *this * rhs;
        return *this;
    }
    VaxFFloat &operator/=(VaxFFloat rhs) {
        *this = *this / rhs;
        return *this;
    }

    // Comparisons
    bool operator==(VaxFFloat rhs) const;
    bool operator!=(VaxFFloat rhs) const {
        return !(*this == rhs);
    }
    bool operator<(VaxFFloat rhs) const;
    bool operator<=(VaxFFloat rhs) const {
        return !(rhs < *this);
    }
    bool operator>(VaxFFloat rhs) const {
        return rhs < *this;
    }
    bool operator>=(VaxFFloat rhs) const {
        return !(*this < rhs);
    }

    // Math functions (VAX F_FLOAT rounded)
    static VaxFFloat abs(VaxFFloat x);
    static VaxFFloat sqrt(VaxFFloat x);
    static VaxFFloat ln(VaxFFloat x);
    static VaxFFloat cos(VaxFFloat x);

  private:
    struct RawTag {};
    constexpr VaxFFloat(uint32_t bits, RawTag) noexcept : bits_(bits) {
    }

    // Pack sign, biased exponent (1..255), and 24-bit mantissa with 1+ guard bits
    static VaxFFloat packRounded(uint32_t sign, int32_t exp, uint64_t mant, int shift_to_24);
    void validate() const;

    uint32_t bits_;
};

using vax_float_t = VaxFFloat;

inline int32_t vaxScalePercent(int32_t value, int32_t percent) {
    return (vax_float_t(value) * (vax_float_t(percent) / 100.0)).trunc();
}
