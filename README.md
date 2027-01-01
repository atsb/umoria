# Umoria

_The Dungeons of Moria_ is a single player dungeon simulation originally
written by Robert Alan Koeneke, with its first public release in 1983.
The game was originally developed using VMS Pascal before being ported to the
C language by James E. Wilson in 1988, and released as _Umoria_.

Moria/Umoria has had many variants over the years, with [_Angband_](http://rephial.org/)
being the most well known. Umoria was also an inspiration for one the most
commercially successful action roguelike games, _Diablo_!

Supported platforms:

  - Windows (x86, x64, ARM64)
  - Linux (x86, x64, ARM64)
  - FreeBSD, NetBSD, and OpenBSD (amd64)


## Umoria 5.8.x releases

The 5.8 release restores VAX F_FLOAT arithmetic for the original VMS Moria
`REAL` calculations. A great deal of _code restoration_ has been
undertaken in the hope of aiding future development of the game. Some examples
of the work done include reformatting the source code with the help of
`clang-tidy` and `clang-format`, modernizing the code to use standard C types,
breaking apart most large functions (many of which had hundreds of lines of code)
into smaller, easier to read functions, and fixing all compiler warnings when
compiling against recent versions of GCC and Clang.

Full details of all changes can be found in the [CHANGELOG](CHANGELOG.md), and
by browsing the commit history.

The supported platform list above reflects the current C++ build targets.


## Notes on Compiling Umoria

The Makefile installs CMake and curses development dependencies through the
native package manager when they are missing. This may require administrator
privileges. CMake 3.20 or later, a C++23 compiler, and `make` are also required.

### Linux and BSD

From the repository root, run:

    $ make

The build output and game data are placed under `build/umoria`.

### Windows

Use Visual Studio C++ tools, CMake, and vcpkg. Install PDCurses for the target
architecture, then configure with the matching vcpkg include and library paths:

    vcpkg install pdcurses:x64-windows
    cmake -S . -B build -A x64 -DCURSES_INCLUDE_DIR=<vcpkg-installed-include> -DCURSES_LIBRARIES=<vcpkg-pdcurses.lib>
    cmake --build build --config Release

Use `x86-windows` with `-A Win32` or `arm64-windows` with `-A ARM64` for the
other supported architectures.


## Historical Documents

Most of the original document files included in the Umoria 5.6 sources have
been placed in the [historical](historical) directory. You will even find the
old CHANGELOG, which tracks all code changes made between versions 4.81 and
5.5.2 (1987-2008). If you'd like to learn more on the development history of
Umoria, these can make for interesting reading.

There is also the original Moria Manual and FAQ. Although these are a little
outdated now they are certainly worth reading as they contain a lot of
interesting and useful information.


## Code of Conduct and Contributions

See here for details on our [Code of Conduct](CODE_OF_CONDUCT.md).

For details on how to contribute to the Umoria project, please read our
[contributing](CONTRIBUTING.md) guide.


## License Information

Umoria is released under the [GNU General Public License v3.0](LICENSE).

In 2007 Ben Asselstine and Ben Shadwick started the
[_free-moria_](http://free-moria.sourceforge.net/) project to re-license
UMoria 5.5.2 under GPL-2 by obtaining permission from all the contributing
authors. A year later they succeeded in their goal and in late 2008 official
maintainer David Grabiner released Umoria 5.6 under a GPL-3.0-or-later license.
