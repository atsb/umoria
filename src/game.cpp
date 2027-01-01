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

// Game initialization and maintenance related functions

#include "headers.h"
#include "version.h"

// holds the previous rnd state
static uint32_t old_seed;

Game_t game = Game_t{};

// gets a new random seed for the random number generator
void seedsInitialize(uint32_t seed) {
    if (seed == 0) {
        // VMS get_seed() returns a time-derived value with its low bit set.
        seed = getCurrentUnixTime() | 1u;
    }

    game.magic_seed = seed;
    game.town_seed = seed;
    setRandomSeed(seed);
}

// change to different random number generator state
void seedSet(uint32_t seed) {
    old_seed = getRandomSeed();

    // want reproducible state here
    setRandomSeed(seed);
}

// restore the normal random generator state
void seedResetToOldSeed() {
    setRandomSeed(old_seed);
}

// Generates a random integer x where 1<=X<=MAXVAL -RAK-
// Matches VMS Moria's VAX MACRO randint implementation
int randomNumber(int const max) {
    int64_t r0 = (int64_t) (rnd() - 1);
    return (int) ((r0 * (int64_t) max) / 2147483647LL) + 1;
}

// Generates a random integer number of NORMAL distribution -RAK-
int randomNumberNormalDistribution(int mean, int standard) {
    vax_float_t u1 = vax_float_t(randomNumber(9999999)) / 10000000.0;
    vax_float_t u2 = vax_float_t(randomNumber(9999999)) / 10000000.0;
    vax_float_t val = vax_float_t::sqrt(vax_float_t(-2.0) * vax_float_t::ln(u1)) *
                      vax_float_t::cos(vax_float_t(6.283) * u2) * standard;
    return val.trunc() + mean;
}

static struct {
    const char *o_prompt;
    bool *o_var;
} game_options[] = {
    {"Running: cut known corners", &config::options::run_cut_corners},
    {"Running: examine potential corners", &config::options::run_examine_corners},
    {"Running: print self during run", &config::options::run_print_self},
    {"Running: stop when map sector changes", &config::options::find_bound},
    {"Running: run through open doors", &config::options::run_ignore_doors},
    {"Prompt to pick up objects", &config::options::prompt_to_pickup},
    {"Rogue like commands", &config::options::use_roguelike_keys},
    {"Show weights in inventory", &config::options::show_inventory_weights},
    {"Highlight and notice mineral seams", &config::options::highlight_seams},
    {"Beep for invalid character", &config::options::error_beep_sound},
    {"Display rest/repeat counts", &config::options::display_counts},
    {nullptr, nullptr},
};

// Set or unset various boolean config::options::display_counts -CJS-
void setGameOptions() {
    putStringClearToEOL("  ESC when finished, y/n to set options, <return> or - to move cursor", Coord_t{0, 0});

    int max;
    for (max = 0; game_options[max].o_prompt != nullptr; max++) {
        vtype_t str = {'\0'};
        (void) snprintf(str, MORIA_MESSAGE_SIZE, "%-38s: %s", game_options[max].o_prompt,
                        (*game_options[max].o_var ? "yes" : "no "));
        putStringClearToEOL(str, Coord_t{max + 1, 0});
    }
    eraseLine(Coord_t{max + 1, 0});

    int option_id = 0;
    while (true) {
        moveCursor(Coord_t{option_id + 1, 40});

        switch (getKeyInput()) {
            case ESCAPE:
                return;
            case '-':
                if (option_id > 0) {
                    option_id--;
                } else {
                    option_id = max - 1;
                }
                break;
            case ' ':
            case '\n':
            case '\r':
                if (option_id + 1 < max) {
                    option_id++;
                } else {
                    option_id = 0;
                }
                break;
            case 'y':
            case 'Y':
                putString("yes", Coord_t{option_id + 1, 40});

                *game_options[option_id].o_var = true;

                if (option_id + 1 < max) {
                    option_id++;
                } else {
                    option_id = 0;
                }
                break;
            case 'n':
            case 'N':
                putString("no ", Coord_t{option_id + 1, 40});

                *game_options[option_id].o_var = false;

                if (option_id + 1 < max) {
                    option_id++;
                } else {
                    option_id = 0;
                }
                break;
            default:
                terminalBellSound();
                break;
        }
    }
}

bool isCurrentGameVersion(uint8_t major, uint8_t minor, uint8_t patch) {
    return major == CURRENT_VERSION_MAJOR && minor == CURRENT_VERSION_MINOR && patch == CURRENT_VERSION_PATCH;
}

int getRandomDirection() {
    int dir;

    do {
        dir = randomNumber(9);
    } while (dir == 5);

    return dir;
}

// map roguelike direction commands into numbers
static char mapRoguelikeKeysToKeypad(char command) {
    switch (command) {
        case 'h':
            return '4';
        case 'y':
            return '7';
        case 'k':
            return '8';
        case 'u':
            return '9';
        case 'l':
            return '6';
        case 'n':
            return '3';
        case 'j':
            return '2';
        case 'b':
            return '1';
        case '.':
            return '5';
        default:
            return command;
    }
}

// Prompts for a direction -RAK-
// Direction memory added, for repeated commands.  -CJS
bool getDirectionWithMemory(char *prompt, int &direction) {
    // used in counted commands. -CJS-
    if (game.use_last_direction) {
        direction = py.prev_dir;
        return true;
    }

    if (prompt == CNIL) {
        prompt = (char *) "Which direction?";
    }

    char command;

    while (true) {
        // Don't end a counted command. -CJS-
        int oldCount = game.command_count;
        if (!getCommand(prompt, command)) {
            game.player_free_turn = true;
            return false;
        }
        game.command_count = oldCount;

        if (config::options::use_roguelike_keys) {
            command = mapRoguelikeKeysToKeypad(command);
        }

        if (command >= '1' && command <= '9' && command != '5') {
            py.prev_dir = command - '0';
            direction = py.prev_dir;
            return true;
        }

        terminalBellSound();
    }
}

// Similar to getDirectionWithMemory(), except that no memory exists,
// and it is allowed to enter the null direction. -CJS-
bool getAllDirections(const char *prompt, int &direction) {
    char command;

    while (true) {
        if (!getCommand(prompt, command)) {
            game.player_free_turn = true;
            return false;
        }

        if (config::options::use_roguelike_keys) {
            command = mapRoguelikeKeysToKeypad(command);
        }

        if (command >= '1' && command <= '9') {
            direction = command - '0';
            return true;
        }

        terminalBellSound();
    }
}

// Restore the terminal and exit
void exitProgram() {
    flushInputBuffer();
    terminalRestore();
    exit(0);
}

// Abort the program with a message displayed on the terminal.
void abortProgram(const char *msg) {
    flushInputBuffer();
    terminalRestore();

    printf("Program was manually aborted with the message:\n");
    printf("%s\n", msg);

    exit(0);
}
