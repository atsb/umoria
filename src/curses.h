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

// Sets up curses for the correct system.

// clang-format off

#ifdef _WIN32
  // this is defined in Windows and also in ncurses
  #undef KEY_EVENT
  #ifdef _MSVC_LANG
    // On Microsoft Visual Studio 2019, this constant also needs to
    // be undefined.  Also, we need to use the PDCurses library rather
    // than a system library, and it has a different include file name.
    #undef MOUSE_MOVED
    #include <curses.h>
  #else
    #include <ncurses/ncurses.h>
  #endif
#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
  #include <curses.h>
#else
  #include <ncurses.h>
#endif

