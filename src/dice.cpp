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

#include "headers.h"

// generates damage for 2d6 style dice rolls
int diceRoll(Dice_t const &dice) {
    auto sum = 0;
    for (auto i = 0; i < dice.dice; i++) {
        sum += randomNumber(dice.sides);
    }
    return sum;
}

// Returns max dice roll value -RAK-
int maxDiceRoll(Dice_t const &dice) {
    return dice.dice * dice.sides;
}
