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

// Store owner's speech text

// clang-format off
#include "headers.h"

// Store owners have different characteristics for pricing and haggling
// Note: Store owners should be added in groups, one for each store
Owner_t store_owners[MAX_OWNERS] = {
    {"Erick the Honest       (Human)      General Store",   250, 0.75, 0.08, 0.04, 0, 12},
    {"Mauglin the Grumpy     (Dwarf)      Armory",        32000, 1.00, 0.12, 0.04, 5,  5},
    {"Arndal Beast-Slayer    (Half-Elf)   Weaponsmith",   10000, 0.85, 0.10, 0.05, 1,  8},
    {"Hardblow the Humble    (Human)      Temple",         3500, 0.75, 0.09, 0.06, 0, 15},
    {"Ga-nat the Greedy      (Gnome)      Alchemist",     12000, 1.20, 0.15, 0.04, 4,  9},
    {"Valeria Starshine      (Elf)        Magic Shop",    32000, 0.75, 0.10, 0.05, 2, 11},
    {"Andy the Friendly      (Halfling)   General Store",   200, 0.70, 0.08, 0.05, 3, 15},
    {"Darg-Low the Grim      (Human)      Armory",        10000, 0.90, 0.11, 0.04, 0,  9},
    {"Oglign Dragon-Slayer   (Dwarf)      Weaponsmith",   32000, 0.95, 0.12, 0.04, 5,  8},
    {"Gunnar the Paladin     (Human)      Temple",         5000, 0.85, 0.10, 0.05, 0, 23},
    {"Mauser the Chemist     (Half-Elf)   Alchemist",     10000, 0.90, 0.11, 0.05, 1,  8},
    {"Gopher the Great!      (Gnome)      Magic Shop",    20000, 1.15, 0.13, 0.06, 4, 10},
    {"Lyar-el the Comely     (Elf)        General Store",   300, 0.65, 0.07, 0.06, 2, 18},
    {"Mauglim the Horrible   (Half-Orc)   Armory",         3000, 1.00, 0.13, 0.05, 6,  9},
    {"Ithyl-Mak the Beastly  (Half-Troll) Weaponsmith",    3000, 1.10, 0.15, 0.06, 7,  8},
    {"Delilah the Pure       (Half-Elf)   Temple",        25000, 0.80, 0.07, 0.06, 1, 20},
    {"Wizzle the Chaotic     (Halfling)   Alchemist",     10000, 0.90, 0.10, 0.06, 3,  8},
    {"Inglorian the Mage     (Human?)     Magic Shop",    32000, 1.00, 0.10, 0.07, 0, 10},
};

const char *speech_sale_accepted[14] = {
    "Done!",
    "Accepted!",
    "Fine.",
    "Agreed!",
    "Ok.",
    "Taken!",
    "You drive a hard bargain, but taken.",
    "You'll force me bankrupt, but it's a deal.",
    "Sigh.  I'll take it.",
    "My poor sick children may starve, but done!",
    "Finally!  I accept.",
    "Robbed again.",
    "A pleasure to do business with you!",
    "My spouse will skin me, but accepted.",
};

const char *speech_selling_haggle_final[3] = {
    "%A2 is my final offer; take it or leave it.",
    "I'll give you no more than %A2.",
    "My patience grows thin.  %A2 is final.",
};

const char *speech_selling_haggle[16] = {
    "%A1 for such a fine item?  HA!  No less than %A2.",
    "%A1 is an insult!  Try %A2 gold pieces.",
    "%A1?!?  You would rob my poor starving children?",
    "Why, I'll take no less than %A2 gold pieces.",
    "Ha!  No less than %A2 gold pieces.",
    "Thou knave!  No less than %A2 gold pieces.",
    "%A1 is far too little, how about %A2?",
    "I paid more than %A1 for it myself, try %A2.",
    "%A1?  Are you mad?!?  How about %A2 gold pieces?",
    "As scrap this would bring %A1.  Try %A2 in gold.",
    "May the fleas of 1000 Orcs molest you.  I want %A2.",
    "My mother you can get for %A1, this costs %A2.",
    "May your chickens grow lips.  I want %A2 in gold!",
    "Sell this for such a pittance?  Give me %A2 gold.",
    "May the Balrog find you tasty!  %A2 gold pieces?",
    "Your mother was a Troll!  %A2 or I'll tell.",
};

const char *speech_buying_haggle_final[3] = {
    "I'll pay no more than %A1; take it or leave it.",
    "You'll get no more than %A1 from me.",
    "%A1 and that's final.",
};

const char *speech_buying_haggle[15] = {
    "%A2 for that piece of junk?  No more than %A1.",
    "For %A2 I could own ten of those.  Try %A1.",
    "%A2?  NEVER!  %A1 is more like it.",
    "Let's be reasonable. How about %A1 gold pieces?",
    "%A1 gold for that junk, no more.",
    "%A1 gold pieces and be thankful for it!",
    "%A1 gold pieces and not a copper more.",
    "%A2 gold?  HA!  %A1 is more like it.",
    "Try about %A1 gold.",
    "I wouldn't pay %A2 for your children, try %A1.",
    "*CHOKE* For that!?  Let's say %A1.",
    "How about %A1?",
    "That looks war surplus!  Say %A1 gold.",
    "I'll buy it as scrap for %A1.",
    "%A2 is too much, let us say %A1 gold.",
};

const char *speech_insulted_haggling_done[5] = {
    "ENOUGH!  You have abused me once too often!",
    "THAT DOES IT!  You shall waste my time no more!",
    "This is getting nowhere.  I'm going home!",
    "BAH!  No more shall you insult me!",
    "Begone!  I have had enough abuse for one day.",
};

const char *speech_get_out_of_my_store[5] = {
    "Out of my place!", "out... Out... OUT!!!",
    "Come back tomorrow.", "Leave my place.  Begone!",
    "Come back when thou art richer.",
};

const char *speech_haggling_try_again[10] = {
    "You will have to do better than that!",
    "That's an insult!",
    "Do you wish to do business or not?",
    "Hah!  Try again.",
    "Ridiculous!",
    "You've got to be kidding!",
    "You'd better be kidding!",
    "You try my patience.",
    "I don't hear you.",
    "Hmmm, nice weather we're having.",
};

const char *speech_sorry[5] = {
    "I must have heard you wrong.", "What was that?",
    "I'm sorry, say that again.", "What did you say?",
    "Sorry, what was that again?",
};
