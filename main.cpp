#include "Dungeon.h"
#include "MoveStack.h"

int main() {
    Dungeon dungeon;
    MoveStack undoStack;
    int current = dungeon.startRoom;

    cout << "=== THE LOST LABYRINTH ===\n";

    while (current != dungeon.exitRoom) {
        dungeon.printFloor(dungeon.floorOf(current), current);

        cout << "\nYou are in room " << current << " (Floor " << dungeon.floorOf(current) + 1
            << ", Row " << dungeon.rowOf(current) + 1
            << ", Col " << dungeon.colOf(current) + 1 << ")\n";
        cout << "Exits:\n";

        // list all neighbours of the current room
        int options[10];
        bool ladderFlag[10];
        int n = 0;
        for (Edge* e = dungeon.graph.getEdges(current); e != NULL; e = e->next) {
            options[n] = e->to;
            ladderFlag[n] = e->isLadder;
            n++;
            cout << "  " << n << ". Room " << e->to
                << (e->isLadder ? " (ladder)" : " (corridor)") << "\n";
        }
        cout << "  0. Undo last move\n  -1. Quit\nChoice: ";

        int choice;
        cin >> choice;

        if (choice == -1) break;
        if (choice == 0) {
            if (undoStack.isEmpty()) cout << "Nothing to undo!\n";
            else current = undoStack.pop();
        }
        else if (choice >= 1 && choice <= n) {
            undoStack.push(current);      // remember where we came from
            current = options[choice - 1];
        }
        else cout << "Invalid choice.\n";
    }

    if (current == dungeon.exitRoom) cout << "\nYou escaped the labyrinth!\n";
    return 0;
}