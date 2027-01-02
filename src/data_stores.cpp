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

// Store data

// clang-format off
#include "headers.h"

// Buying and selling adjustments for character race VS store owner race
vax_float_t race_gold_adjustments[PLAYER_MAX_RACES][PLAYER_MAX_RACES] = {
    //Hum, HfE, Elf, Hal, Gno, Dwa, HfO, HfT
    { 0.00, 0.05, 0.05, 0.10, 0.13, 0.15, 0.20, 0.25 }, // Human
    { 0.10, 0.00, 0.00, 0.05, 0.10, 0.20, 0.25, 0.30 }, // Half-Elf
    { 0.10, 0.05, 0.00, 0.05, 0.10, 0.20, 0.25, 0.30 }, // Elf
    { 0.15, 0.10, 0.05, -0.05, 0.05, 0.10, 0.15, 0.30 }, // Halfling
    { 0.15, 0.15, 0.10, 0.05, -0.05, 0.10, 0.15, 0.30 }, // Gnome
    { 0.15, 0.20, 0.20, 0.10, 0.10, -0.05, 0.25, 0.35 }, // Dwarf
    { 0.15, 0.20, 0.25, 0.15, 0.15, 0.30, 0.10, 0.15 }, // Half-Orc
    { 0.10, 0.15, 0.15, 0.10, 0.10, 0.30, 0.10, 0.10 }, // Half-Troll
};

// game_objects[] index of objects that may appear in the store
uint16_t store_choices[MAX_STORES][STORE_MAX_ITEM_TYPES] = {
    // General Store
    {
        366, 365, 364,  84,  84, 365, 123, 366, 365, 350, 349, 348, 347,
        346, 346, 345, 345, 345, 344, 344, 344, 344, 344, 344, 344, 344,
    },
    // Armory
    {
        94,  95,  96, 109, 103, 104, 105, 106, 110, 111, 112, 114, 116,
        124, 125, 126, 127, 129, 103, 104, 124, 125, 91,  92,  95,  96,
    },
    // Weaponsmith
    {
        29, 30, 34, 37, 45, 49, 57, 58, 59, 65, 67, 68, 73,
        74, 75, 77, 79, 80, 81, 83, 29, 30, 80, 83, 80, 83,
    },
    // Temple
    {
        322, 323, 324, 325, 180, 180, 233, 237, 240, 241, 361, 362, 57,
        58,  59, 260, 358, 359, 265, 237, 237, 240, 240, 241, 323, 359,
    },
    // Alchemy shop
    {
        173, 174, 175, 351, 351, 352, 353, 354, 355, 356, 357, 206, 227,
        230, 236, 252, 253, 352, 353, 354, 355, 356, 359, 363, 359, 359,
    },
    // Magic-User store
    {
        318, 141, 142, 153, 164, 167, 168, 140, 319, 320, 320, 321, 269,
        270, 282, 286, 287, 292, 293, 294, 295, 308, 269, 290, 319, 282,
    },
};
