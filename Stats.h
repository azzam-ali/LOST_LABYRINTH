#pragma once
#include <iostream>
#include "Player.h"

// ---------------------------------------------------------------
//  Stats.h : end-of-game statistics, ordered with BUBBLE SORT
//  O(n^2) worst and average, O(n) if already sorted (early exit).
//  n is only 4 here, so a simple sort is the right choice.
// ---------------------------------------------------------------

struct Stat {
    const char* label;
    int value;
};

// biggest value first
inline void bubbleSortStats(Stat stats[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (stats[i].value < stats[i + 1].value) {
                Stat temp = stats[i];
                stats[i] = stats[i + 1];
                stats[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) return;      // nothing moved, so the array is sorted
    }
}

inline void showStats(Player& player) {
    Stat stats[4] = {
        { "Monsters defeated", player.monstersKilled },
        { "Rooms explored",    player.roomsExplored },
        { "Damage dealt",      player.damageDealt },
        { "Potions used",      player.potionsUsed }
    };
    bubbleSortStats(stats, 4);

    std::cout << "\n--- Your journey (highest first) ---\n";
    for (int i = 0; i < 4; i++) {
        std::cout << "  " << stats[i].label;
        for (int s = (int)std::string(stats[i].label).size(); s < 18; s++) std::cout << ' ';
        std::cout << ": " << stats[i].value << "\n";
    }
}
