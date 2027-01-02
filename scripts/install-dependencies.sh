#!/bin/sh
# Copyright (c) 2026 atsb
# SPDX-License-Identifier: GPL-3.0-or-later
#
# This file is part of Umoria.
#
# Umoria is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# Umoria is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with Umoria. If not, see <https://www.gnu.org/licenses/>.
#
set -eu

as_root() {
    if [ "$(id -u)" -eq 0 ]; then
        "$@"
    elif command -v sudo >/dev/null 2>&1; then
        sudo "$@"
    elif command -v doas >/dev/null 2>&1; then
        doas "$@"
    else
        echo "This dependency install needs root, sudo, or doas." >&2
        exit 1
    fi
}

has_curses_headers() {
    [ -r /usr/include/curses.h ] || [ -r /usr/local/include/curses.h ]
}

has_curses_pkg_config() {
    command -v pkg-config >/dev/null 2>&1 &&
        { pkg-config --exists ncurses || pkg-config --exists ncursesw; }
}

os=$(uname -s)
need_curses=1
if has_curses_headers || has_curses_pkg_config; then
    need_curses=0
fi

case "$os" in
    Linux)
        if command -v apt-get >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root apt-get update
                as_root apt-get install -y cmake pkg-config libncurses-dev
            fi
        elif command -v dnf >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root dnf install -y cmake pkgconf-pkg-config ncurses-devel
            fi
        elif command -v yum >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root yum install -y cmake pkgconfig ncurses-devel
            fi
        elif command -v pacman >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root pacman -S --needed --noconfirm cmake pkgconf ncurses
            fi
        elif command -v apk >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root apk add cmake pkgconf ncurses-dev
            fi
        elif command -v zypper >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1 || [ "$need_curses" -eq 1 ]; then
                as_root zypper --non-interactive install cmake pkg-config ncurses-devel
            fi
        else
            echo "No supported Linux package manager found; install CMake and ncurses development files." >&2
            exit 1
        fi
        ;;
    FreeBSD)
        if ! command -v cmake >/dev/null 2>&1; then
            as_root pkg install -y cmake
        fi
        if [ "$need_curses" -eq 1 ]; then
            as_root pkg install -y ncurses
        fi
        ;;
    OpenBSD)
        if ! command -v cmake >/dev/null 2>&1; then
            as_root pkg_add cmake
        fi
        if [ "$need_curses" -eq 1 ]; then
            as_root pkg_add ncurses
        fi
        ;;
    NetBSD)
        if command -v pkgin >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1; then
                as_root pkgin -y install cmake
            fi
            if [ "$need_curses" -eq 1 ]; then
                as_root pkgin -y install ncurses
            fi
        elif command -v pkg_add >/dev/null 2>&1; then
            if ! command -v cmake >/dev/null 2>&1; then
                as_root pkg_add cmake
            fi
            if [ "$need_curses" -eq 1 ]; then
                as_root pkg_add ncurses
            fi
        else
            echo "No NetBSD package manager found; install CMake and ncurses development files." >&2
            exit 1
        fi
        ;;
    *)
        echo "Unsupported platform: $os. Use the Windows CMake/vcpkg build or a supported Linux/BSD host." >&2
        exit 1
        ;;
esac
