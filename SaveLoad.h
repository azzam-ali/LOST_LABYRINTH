#pragma once
#include <fstream>
#include <cstdio>
#include "Dungeon.h"
#include "Player.h"
#include "MoveStack.h"
#include "VisitHistory.h"
#include "AVLTree.h"

// ---------------------------------------------------------------
//  SaveLoad.h : file handling for one game in progress
//  Saved: player + inventory, current room, every room's contents,
//  the undo stack and the visit history.
//  Save and load are both O(rooms + items + moves).
// ---------------------------------------------------------------

// everything that changes during one run
struct GameState {
    Dungeon dungeon;
    Player player;
    MoveStack undo;
    VisitHistory history;
    int current;
    GameState() { current = dungeon.startRoom; }
};

const char* const SAVE_FILE = "savegame.txt";
const char* const SAVE_TAG = "LABYRINTH_SAVE_1";

// writes to a temporary file first, so a failed save cannot ruin the old one
inline bool saveGame(GameState& g, const char* file) {
    string tempName = string(file) + ".tmp";
    ofstream out(tempName.c_str());
    if (!out) return false;

    out << SAVE_TAG << "\n";
    g.player.save(out);
    out << g.current << "\n";

    for (int i = 0; i < TOTAL_ROOMS; i++) {
        Room& r = g.dungeon.rooms[i];
        out << r.visited << " " << r.itemId << " " << r.monsterCount << " "
            << r.monsters[0] << " " << r.monsters[1] << " " << r.monsters[2] << "\n";
    }

    out << g.undo.size() << "\n";
    for (int i = 0; i < g.undo.size(); i++) out << g.undo.get(i) << " ";
    out << "\n" << g.history.getSize() << "\n";
    for (HistNode* cur = g.history.getHead(); cur != NULL; cur = cur->next) out << cur->room << " ";
    out << "\nEND\n";

    out.close();
    if (!out) { remove(tempName.c_str()); return false; }
    remove(file);                               // Windows will not rename over a file
    return rename(tempName.c_str(), file) == 0;
}

inline bool validRoom(int id) { return id >= 0 && id < TOTAL_ROOMS; }

// Fills a brand new GameState from the file. Returns false if the file is
// missing or damaged; the caller then throws the half-filled state away.
inline bool loadGame(GameState& g, const char* file, ItemHashTable& items, AVLTree& monsters) {
    ifstream in(file);
    string tag;
    if (!(in >> tag) || tag != SAVE_TAG) return false;

    g.player.load(in);
    if (!in || g.player.maxHealth <= 0 || g.player.health <= 0
        || g.player.health > g.player.maxHealth) return false;
    for (InvNode* cur = g.player.inventory.getHead(); cur != NULL; cur = cur->next)
        if (items.find(cur->itemId) == NULL) return false;

    if (!(in >> g.current) || !validRoom(g.current)) return false;

    for (int i = 0; i < TOTAL_ROOMS; i++) {
        Room& r = g.dungeon.rooms[i];
        if (!(in >> r.visited >> r.itemId >> r.monsterCount
                 >> r.monsters[0] >> r.monsters[1] >> r.monsters[2])) return false;
        if (r.monsterCount < 0 || r.monsterCount > 3) return false;
        if (r.itemId != 0 && items.find(r.itemId) == NULL) return false;
        for (int m = 0; m < r.monsterCount; m++)
            if (monsters.search(r.monsters[m]) == NULL) return false;
    }

    int n = 0, room = 0;
    if (!(in >> n) || n < 0 || n > STACK_SIZE) return false;
    for (int i = 0; i < n; i++) {
        if (!(in >> room) || !validRoom(room)) return false;
        g.undo.push(room);
    }
    if (!(in >> n) || n < 0) return false;
    for (int i = 0; i < n; i++) {
        if (!(in >> room) || !validRoom(room)) return false;
        g.history.record(room);
    }
    return (in >> tag) && tag == "END";
}
