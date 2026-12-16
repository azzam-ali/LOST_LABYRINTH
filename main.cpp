#include "Input.h"
#include "Dungeon.h"
#include "MapTools.h"
#include "AVLTree.h"
#include "Combat.h"
#include "SaveLoad.h"
#include "Stats.h"
#include "Leaderboard.h"

const char* const SCORE_FILE = "leaderboard.txt";

// small record used only for the AVL demo
MonsterType demoMonster(int id) {
    return MonsterType(id, "Demo", 10, 1, ELEM_NONE, ELEM_NONE, "");
}

// shows each rotation case on a fresh tree, then insert + delete on a bigger one
void avlDemo() {
    cout << "\n=== AVL DEMO: the four rotation cases (3 inserts each) ===\n";
    int cases[4][3] = { {30, 20, 10}, {10, 20, 30}, {30, 10, 20}, {10, 30, 20} };
    const char* names[4] = { "LL case: 30, 20, 10", "RR case: 10, 20, 30",
                             "LR case: 30, 10, 20", "RL case: 10, 30, 20" };
    for (int i = 0; i < 4; i++) {
        AVLTree t;
        t.setVerbose(true);
        cout << "\n" << names[i] << "\n";
        for (int j = 0; j < 3; j++) t.insert(demoMonster(cases[i][j]));
        t.printTree();
    }

    cout << "\n=== Bigger tree: insert 10, 20, 30, 40, 50, 25 ===\n";
    AVLTree t;
    t.setVerbose(true);
    int ids[6] = { 10, 20, 30, 40, 50, 25 };
    for (int i = 0; i < 6; i++) t.insert(demoMonster(ids[i]));
    t.printTree();
    cout << "Height: " << t.getHeight() << ", total rotations: " << t.getRotations() << "\n";

    cout << "\nDelete 20 (a node with two children):\n";
    t.remove(20);
    t.printTree();
    cout << "Inorder after delete:\n";
    t.inorder(false);
}

void bestiaryMenu(AVLTree& db) {
    while (true) {
        cout << "\n=== BESTIARY (monster types stored in an AVL tree) ===\n"
            << "  Monster types: " << db.size() << "   Tree height: " << db.getHeight() << "\n"
            << "  1. All monsters (inorder, sorted by ID)\n"
            << "  2. Preorder traversal\n"
            << "  3. Postorder traversal\n"
            << "  4. Tree diagram (height + balance factors)\n"
            << "  5. Look up a monster by ID\n"
            << "  6. AVL demo (rotations and deletion)\n"
            << "  0. Back\nChoice: ";
        int c = readInt();
        if (c == 0) return;
        else if (c == 1) { cout << "\nInorder:\n"; db.inorder(true); }
        else if (c == 2) { cout << "\nPreorder (ids):\n"; db.preorder(false); }
        else if (c == 3) { cout << "\nPostorder (ids):\n"; db.postorder(false); }
        else if (c == 4) { cout << "\n"; db.printTree(); }
        else if (c == 5) {
            cout << "Monster ID (101-110): ";
            int id = readInt();
            MonsterType* m = db.search(id);
            if (m == NULL) cout << "No monster with ID " << id << ".\n";
            else { cout << "\n"; m->print(); }
        }
        else if (c == 6) avlDemo();
        else cout << "Invalid choice.\n";
    }
}

// shows a banner when the player changes floor (ladder up or down)
void checkFloorChange(Dungeon& dungeon, int oldRoom, int newRoom) {
    int a = dungeon.floorOf(oldRoom);
    int b = dungeon.floorOf(newRoom);
    if (a == b) return;
    const char* mood[3] = { "The Flooded Cellars.", "The Abandoned Barracks.", "The Black Halls." };
    cout << "\n##################################\n";
    if (b > a) cout << "  You climb the ladder up to FLOOR " << b + 1 << "...\n";
    else       cout << "  You climb back down to FLOOR " << b + 1 << "...\n";
    cout << "  " << mood[b] << "\n";
    cout << "##################################\n";
}

// called every time the player enters a room. Returns false if the player died here.
bool enterRoom(Dungeon& dungeon, Player& player, ItemHashTable& db, AVLTree& monsterDB, int room) {
    Room& r = dungeon.rooms[room];

    if (!r.visited) {
        r.visited = true;
        player.roomsExplored++;     // only counts new rooms
    }

    // monsters in this room? fight first
    if (r.monsterCount > 0) {
        bool survived = runCombat(player, db, monsterDB, r.monsters, r.monsterCount);
        if (!survived) return false;
        r.monsterCount = 0;         // room is cleared, monsters will not come back
    }

    // loot
    if (r.itemId != 0) {
        Item* it = db.find(r.itemId);   // hash table lookup
        if (it != NULL) {
            cout << "\n*** You found: " << it->name << "! ***\n  " << it->description << "\n";
            player.inventory.addItem(r.itemId);
            if (it->type == ITEM_MAP) player.hasMap = true;
        }
        r.itemId = 0;                   // item is taken
    }
    return true;
}

void escapeSequence(Player& player) {
    cout << "\n==========================================\n";
    cout << "  The Warden has fallen.\n";
    cout << "  A heavy door groans open at the end of the hall.\n";
    cout << "  Cold, fresh air and daylight pour in.\n";
    cout << "  You step outside. YOU ESCAPED THE LOST LABYRINTH!\n";
    cout << "==========================================\n";
    cout << "  Health left: " << player.health << "/" << player.maxHealth << "\n";
}

void gameOver() {
    cout << "\n==========================================\n";
    cout << "  GAME OVER - the labyrinth claims another soul.\n";
    cout << "==========================================\n";
}

int finalScore(Player& player, bool escaped) {
    int score = player.monstersKilled * 100 + player.roomsExplored * 10
              + player.damageDealt - player.potionsUsed * 20;
    if (escaped) score += 1000 + player.health * 5;
    return score > 0 ? score : 0;
}

// end screen: statistics (bubble sort) and leaderboard (merge sort)
void finishGame(Player& player, bool escaped) {
    if (escaped) escapeSequence(player);
    else gameOver();
    showStats(player);

    ScoreEntry e;
    e.name = player.name;
    e.score = finalScore(player, escaped);
    e.escaped = escaped ? 1 : 0;
    e.kills = player.monstersKilled;
    e.rooms = player.roomsExplored;
    cout << "\n  FINAL SCORE: " << e.score << "\n";

    Leaderboard board;
    board.load(SCORE_FILE);
    board.add(e);
    if (!board.save(SCORE_FILE)) cout << "(Could not write " << SCORE_FILE << ")\n";
    board.display();

    cout << "Press Enter to return to the main menu...";
    readLine();
}

void drawScreen(GameState& g) {
    Dungeon& dungeon = g.dungeon;
    int current = g.current;
    dungeon.printFloor(dungeon.floorOf(current), current);

    cout << "\nHP: "; g.player.printHealthBar(); cout << "\n";
    cout << "You are in room " << current << " (Floor " << dungeon.floorOf(current) + 1
        << ", Row " << dungeon.rowOf(current) + 1
        << ", Col " << dungeon.colOf(current) + 1 << ")\n";
    cout << dungeon.describe(current) << "\n";
}

// plays until the player escapes, dies or quits to the main menu
void playGame(GameState& g, ItemHashTable& itemDB, AVLTree& monsterDB, bool unsaved) {
    Dungeon& dungeon = g.dungeon;
    Player& player = g.player;

    while (g.current != dungeon.exitRoom && player.isAlive()) {
        drawScreen(g);
        cout << "Exits:\n";

        // list all neighbours of the current room
        int options[10];
        int n = 0;
        for (Edge* e = dungeon.graph.getEdges(g.current); e != NULL && n < 10; e = e->next) {
            options[n] = e->to;
            n++;
            cout << "  " << n << ". " << dungeon.directionName(g.current, e->to)
                << " -> room " << e->to << "\n";
        }
        cout << "Actions:\n"
            << "   0. Undo last move          -4. Use map" << (player.hasMap ? "" : " (none yet)") << "\n"
            << "  -1. Quit to main menu       -5. Visit history\n"
            << "  -2. Player info/inventory   -6. Bestiary\n"
            << "  -3. Quick heal              -7. Save game\n"
            << "Choice: ";

        int choice = readInt();

        if (choice == -1) {
            if (!unsaved) return;
            cout << "Unsaved progress will be lost. Quit? (1 = yes, 0 = no): ";
            if (readInt() == 1) return;
        }
        else if (choice == -2) {
            player.printStatus(itemDB);
            cout << "Sort inventory? (1 = by name, 2 = by damage, 0 = no): ";
            int s = readInt();
            if (s == 1 || s == 2) {
                player.inventory.insertionSort(itemDB, s == 2);
                player.inventory.display(itemDB);
                unsaved = true;
            }
        }
        else if (choice == -3) {
            if (player.quickHeal(itemDB)) unsaved = true;
        }
        else if (choice == -4) {
            if (!player.hasMap) cout << "You have not found a map yet!\n";
            else {
                cout << "Map: 1 = DFS (this floor), 2 = BFS (shortest route), 3 = DFS (all 81 rooms): ";
                int m = readInt();
                if (m == 1) showDFS(dungeon, g.current, false);
                else if (m == 2) showBFS(dungeon, g.current);
                else if (m == 3) showDFS(dungeon, g.current, true);
                else cout << "Invalid choice.\n";
                cout << "Press Enter to continue...";
                readLine();
            }
        }
        else if (choice == -5) {
            g.history.showForward();
            g.history.showBackward();
            cout << "Press Enter to continue...";
            readLine();
        }
        else if (choice == -6) {
            bestiaryMenu(monsterDB);
        }
        else if (choice == -7) {
            if (saveGame(g, SAVE_FILE)) { cout << "\nGame saved.\n"; unsaved = false; }
            else cout << "\nSave FAILED - check that the folder can be written to.\n";
        }
        else if (choice == 0) {
            if (g.undo.isEmpty()) cout << "Nothing to undo!\n";
            else {
                int oldRoom = g.current;
                g.current = g.undo.pop();
                checkFloorChange(dungeon, oldRoom, g.current);
                g.history.record(g.current);
                unsaved = true;
            }
        }
        else if (choice >= 1 && choice <= n) {
            g.undo.push(g.current);      // remember where we came from
            int oldRoom = g.current;
            g.current = options[choice - 1];
            checkFloorChange(dungeon, oldRoom, g.current);
            enterRoom(dungeon, player, itemDB, monsterDB, g.current);   // may start a fight
            g.history.record(g.current);
            unsaved = true;
        }
        else cout << "Invalid choice.\n";
    }

    finishGame(player, player.isAlive());
}

void newGame(ItemHashTable& itemDB, AVLTree& monsterDB) {
    GameState* g = new GameState;     // fresh dungeon, player, stack and history

    cout << "Enter your name (Enter = Hero): ";
    string name = readLine();
    if (name.size() > 20) name = name.substr(0, 20);
    if (!name.empty()) g->player.name = name;

    g->player.giveStartingKit();
    enterRoom(g->dungeon, g->player, itemDB, monsterDB, g->current);
    g->history.record(g->current);

    cout << "\nYou wake on cold stone, " << g->player.name << ". Your weapons are beside you.\n"
        << "Somewhere three floors up is the only way out.\n"
        << "Find the ladders, survive what lives here, and escape.\n";

    playGame(*g, itemDB, monsterDB, true);
    delete g;
}

void loadSavedGame(ItemHashTable& itemDB, AVLTree& monsterDB) {
    GameState* g = new GameState;
    if (loadGame(*g, SAVE_FILE, itemDB, monsterDB)) {
        cout << "\nWelcome back, " << g->player.name << ".\n";
        playGame(*g, itemDB, monsterDB, false);
    }
    else cout << "\nNo usable save found (" << SAVE_FILE << " is missing or damaged).\n";
    delete g;
}

int main() {
    ItemHashTable itemDB;          // item database (hash table)
    itemDB.loadDefaults();
    AVLTree monsterDB;             // monster type database (AVL tree)
    monsterDB.loadDefaults();

    while (true) {
        cout << "\n======================================\n"
            << "        THE LOST LABYRINTH\n"
            << "======================================\n"
            << "  1. New Game\n"
            << "  2. Load Game\n"
            << "  3. Leaderboard\n"
            << "  4. Quit\n"
            << "Choice: ";
        int c = readInt();
        if (c == 1) newGame(itemDB, monsterDB);
        else if (c == 2) loadSavedGame(itemDB, monsterDB);
        else if (c == 3) {
            Leaderboard board;
            board.load(SCORE_FILE);
            board.display();
        }
        else if (c == 4) break;
        else cout << "Invalid choice.\n";
    }
    cout << "Farewell.\n";
    return 0;
}
