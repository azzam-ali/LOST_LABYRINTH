#include "Dungeon.h"
#include "MoveStack.h"
#include "Player.h"
#include "MapTools.h"
#include "VisitHistory.h"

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

// called every time the player enters a room
void enterRoom(Dungeon& dungeon, Player& player, ItemHashTable& db, int room) {
    Room& r = dungeon.rooms[room];

    if (!r.visited) {
        r.visited = true;
        player.roomsExplored++;     // only counts new rooms
    }

    if (r.itemId != 0) {
        Item* it = db.find(r.itemId);   // hash table lookup
        if (it != NULL) {
            cout << "\n*** You found: " << it->name << "! ***\n  " << it->description << "\n";
            player.inventory.addItem(r.itemId);
            if (it->type == ITEM_MAP) player.hasMap = true;
        }
        r.itemId = 0;                   // item is taken
    }
}

int main() {
    Dungeon dungeon;
    MoveStack undoStack;
    VisitHistory history;
    ItemHashTable itemDB;          // item database (hash table)
    itemDB.loadDefaults();

    Player player("Hero");
    player.giveStartingKit();

    int current = dungeon.startRoom;
    enterRoom(dungeon, player, itemDB, current);
    history.record(current);

    cout << "=== THE LOST LABYRINTH ===\n";

    while (current != dungeon.exitRoom) {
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
        cout << "  -5. Visit history\nChoice: ";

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
        else if (choice == 0) {
            if (undoStack.isEmpty()) cout << "Nothing to undo!\n";
            else {
                current = undoStack.pop();
                history.record(current);
            }
        }
        else if (choice >= 1 && choice <= n) {
            undoStack.push(current);      // remember where we came from
            current = options[choice - 1];
            enterRoom(dungeon, player, itemDB, current);
            history.record(current);
        }
        else cout << "Invalid choice.\n";
    }

    if (current == dungeon.exitRoom) cout << "\nYou escaped the labyrinth!\n";

    // keeps the console window open in Visual Studio
    cout << "\nPress Enter to close...";
    cin.ignore(10000, '\n');
    cin.get();
    return 0;
}