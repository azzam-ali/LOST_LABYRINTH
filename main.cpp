#include "Dungeon.h"
#include "MoveStack.h"
#include "Player.h"
#include "MapTools.h"
#include "VisitHistory.h"
#include "AVLTree.h"
#include "Combat.h"
// reads a number safely (typing a letter will not break the game)
int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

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
    cout << "\n##################################\n";
    if (b > a) cout << "  You climb the ladder up to FLOOR " << b + 1 << "...\n";
    else       cout << "  You climb back down to FLOOR " << b + 1 << "...\n";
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

void printStats(Player& player) {
    cout << "  Monsters defeated : " << player.monstersKilled << "\n"
        << "  Rooms explored    : " << player.roomsExplored << "\n"
        << "  Damage dealt      : " << player.damageDealt << "\n"
        << "  Potions used      : " << player.potionsUsed << "\n";
}

void escapeSequence(Player& player) {
    cout << "\n==========================================\n";
    cout << "  The Warden crumbles to dust...\n";
    cout << "  A heavy door groans open at the end of the hall.\n";
    cout << "  Cold, fresh air and daylight pour in.\n";
    cout << "  You step outside. YOU ESCAPED THE LOST LABYRINTH!\n";
    cout << "==========================================\n";
    printStats(player);
    cout << "  Health left       : " << player.health << "/" << player.maxHealth << "\n";
}

void gameOver(Player& player) {
    cout << "\n==========================================\n";
    cout << "  GAME OVER - the labyrinth claims another soul.\n";
    cout << "==========================================\n";
    printStats(player);
}

int main() {
    Dungeon dungeon;
    MoveStack undoStack;
    VisitHistory history;
    ItemHashTable itemDB;          // item database (hash table)
    itemDB.loadDefaults();
    AVLTree monsterDB;             // monster type database (AVL tree)
    monsterDB.loadDefaults();

    Player player("Hero");
    player.giveStartingKit();

    int current = dungeon.startRoom;
    enterRoom(dungeon, player, itemDB, monsterDB, current);
    history.record(current);

    cout << "=== THE LOST LABYRINTH ===\n";

    while (current != dungeon.exitRoom && player.isAlive()) {
        dungeon.printFloor(dungeon.floorOf(current), current);

        cout << "\nHP: "; player.printHealthBar(); cout << "\n";
        cout << "You are in room " << current << " (Floor " << dungeon.floorOf(current) + 1
            << ", Row " << dungeon.rowOf(current) + 1
            << ", Col " << dungeon.colOf(current) + 1 << ")\n";
        cout << "Exits:\n";

        // list all neighbours of the current room
        int options[10];
        int n = 0;
        for (Edge* e = dungeon.graph.getEdges(current); e != NULL; e = e->next) {
            options[n] = e->to;
            n++;
            cout << "  " << n << ". Room " << e->to
                << (e->isLadder ? " (ladder)" : " (corridor)") << "\n";
        }
        cout << "  0. Undo last move\n  -1. Quit\n  -2. Player info / inventory\n  -3. Quick heal\n";
        cout << "  -4. Use map" << (player.hasMap ? "" : " (no map yet)") << "\n";
        cout << "  -5. Visit history\n  -6. Bestiary (monster database)\nChoice: ";

        int choice = readInt();

        if (choice == -1) break;
        if (choice == -2) {
            player.printStatus(itemDB);
            cout << "Sort inventory? (1 = by name, 2 = by damage, 0 = no): ";
            int s = readInt();
            if (s == 1 || s == 2) {
                player.inventory.insertionSort(itemDB, s == 2);
                player.inventory.display(itemDB);
            }
        }
        else if (choice == -3) {
            player.quickHeal(itemDB);
        }
        else if (choice == -4) {
            if (!player.hasMap) cout << "You have not found a map yet!\n";
            else {
                cout << "Map: 1 = DFS (explore order), 2 = BFS (shortest route): ";
                int m = readInt();
                if (m == 1) showDFS(dungeon, current);
                else if (m == 2) showBFS(dungeon, current);
            }
        }
        else if (choice == -5) {
            history.showForward();
            history.showBackward();
        }
        else if (choice == -6) {
            bestiaryMenu(monsterDB);
        }
        else if (choice == 0) {
            if (undoStack.isEmpty()) cout << "Nothing to undo!\n";
            else {
                int oldRoom = current;
                current = undoStack.pop();
                checkFloorChange(dungeon, oldRoom, current);
                history.record(current);
            }
        }
        else if (choice >= 1 && choice <= n) {
            undoStack.push(current);      // remember where we came from
            int oldRoom = current;
            current = options[choice - 1];
            checkFloorChange(dungeon, oldRoom, current);
            enterRoom(dungeon, player, itemDB, monsterDB, current);   // may start a fight
            history.record(current);
        }
        else cout << "Invalid choice.\n";
    }

    if (!player.isAlive()) gameOver(player);
    else if (current == dungeon.exitRoom) escapeSequence(player);

    // keeps the console window open in Visual Studio
    cout << "\nPress Enter to close...";
    cin.ignore(10000, '\n');
    cin.get();
    return 0;
}