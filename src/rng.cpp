// Copyright (c) 1981-86 Robert A. Koeneke
// Copyright (c) 1987-94 James E. Wilson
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

// Random number generator

#include "headers.h"

// 32 bit seed
static uint32_t rnd_seed;

uint32_t getRandomSeed() {
    return rnd_seed;
}

void setRandomSeed(uint32_t seed) {
    rnd_seed = seed;
}

// Match the VAX MACRO generator used by VMS Moria:
//   mull2 #16807,seed
//   bicl2 #^X80000000,seed
// A zero seed remains zero, as it does in the VMS macro.
int32_t rnd() {
    rnd_seed = (rnd_seed * 16807u) & 0x7FFFFFFFu;
    return (int32_t) rnd_seed;
}
