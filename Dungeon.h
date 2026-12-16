#pragma once
#include <string>
#include "Graph.h"

const int FLOORS = 3;
const int ROWS = 3;
const int COLS = 9;   // 3 x 9 = 27 rooms per floor

// what is inside one room
struct Room {
    bool visited;
    int itemId;          // 0 = nothing, otherwise an id from the item hash table
    int monsters[3];     // monster type ids (keys of the AVL tree) waiting in this room
    int monsterCount;    // 0 = no monsters (or room already cleared)
    Room() {
        visited = false;
        itemId = 0;
        monsterCount = 0;
        for (int i = 0; i < 3; i++) monsters[i] = 0;
    }
};

class Dungeon {
public:
    int layout[FLOORS][ROWS][COLS];  // 2D arrays hold the room ids of each floor
    Room rooms[TOTAL_ROOMS];         // one Room per vertex id
    Graph graph;
    int startRoom, exitRoom;

    int roomId(int f, int r, int c) { return f * 27 + r * 9 + c; }
    int floorOf(int id) { return id / 27; }
    int rowOf(int id) { return (id % 27) / 9; }
    int colOf(int id) { return id % 9; }
    // puts one monster type into a room (max 3 per room)
    void addMonster(int room, int typeId) {
        if (rooms[room].monsterCount < 3)
            rooms[room].monsters[rooms[room].monsterCount++] = typeId;
    }
    Dungeon() {
        // fill the layout arrays with room ids
        for (int f = 0; f < FLOORS; f++)
            for (int r = 0; r < ROWS; r++)
                for (int c = 0; c < COLS; c++)
                    layout[f][r][c] = roomId(f, r, c);

        for (int f = 0; f < FLOORS; f++) {
            // every row is a straight corridor
            for (int r = 0; r < ROWS; r++)
                for (int c = 0; c < COLS - 1; c++)
                    graph.addEdge(roomId(f, r, c), roomId(f, r, c + 1), false);

            // vertical corridors join the rows (so the floor stays connected)
            graph.addEdge(roomId(f, 0, 2), roomId(f, 1, 2), false);
            graph.addEdge(roomId(f, 0, 8), roomId(f, 1, 8), false);
            graph.addEdge(roomId(f, 1, 0), roomId(f, 2, 0), false);
            graph.addEdge(roomId(f, 1, 5), roomId(f, 2, 5), false);
        }

        // ladders: floor 1 -> 2 at bottom right, floor 2 -> 3 at top left
        graph.addEdge(roomId(0, 2, 8), roomId(1, 2, 8), true);
        graph.addEdge(roomId(1, 0, 0), roomId(2, 0, 0), true);

        startRoom = roomId(0, 0, 0);
        exitRoom = roomId(2, 2, 8);

        // place items in rooms (20 = Ancient Map, 10/11/12 = potions)
        rooms[roomId(0, 0, 4)].itemId = 20;
        rooms[roomId(1, 1, 3)].itemId = 20;
        rooms[roomId(2, 2, 3)].itemId = 20;
        rooms[roomId(0, 2, 2)].itemId = 12;
        rooms[roomId(1, 2, 6)].itemId = 10;
        rooms[roomId(2, 0, 5)].itemId = 11;
        // extra potions off the short route: a reward for exploring
        rooms[roomId(0, 0, 7)].itemId = 10;
        rooms[roomId(1, 0, 8)].itemId = 11;
        rooms[roomId(2, 1, 1)].itemId = 11;
        // place monsters (ids 101-110 are the monster types in the AVL tree)
// floor 1: easy monsters
        addMonster(roomId(0, 0, 3), 101);
        addMonster(roomId(0, 1, 3), 102);
        addMonster(roomId(0, 1, 5), 101);
        addMonster(roomId(0, 1, 5), 102);      // two monsters in one room
        addMonster(roomId(0, 2, 4), 103);
        // floor 2: medium monsters
        addMonster(roomId(1, 0, 3), 103);
        addMonster(roomId(1, 0, 6), 104);
        addMonster(roomId(1, 1, 4), 102);      // guards the short way up
        addMonster(roomId(1, 1, 1), 102);
        addMonster(roomId(1, 1, 1), 104);
        addMonster(roomId(1, 1, 7), 105);
        addMonster(roomId(1, 2, 1), 104);
        addMonster(roomId(1, 2, 1), 105);
        addMonster(roomId(1, 2, 1), 101);      // third one waits in the queue
        addMonster(roomId(1, 2, 4), 106);
        // floor 3: hard monsters, the Warden guards the only way to the exit
        addMonster(roomId(2, 0, 2), 106);
        addMonster(roomId(2, 0, 7), 107);
        addMonster(roomId(2, 1, 4), 108);
        addMonster(roomId(2, 1, 6), 107);
        addMonster(roomId(2, 1, 6), 108);
        addMonster(roomId(2, 2, 1), 109);
        addMonster(roomId(2, 2, 6), 109);
        addMonster(roomId(2, 2, 6), 106);
        addMonster(roomId(2, 2, 6), 103);      // third one waits in the queue
        addMonster(roomId(2, 2, 7), 110);
    }

    // the room BFS should lead to: the ladder going up, or the exit on floor 3
    int targetRoom(int floor) {
        if (floor == 0) return roomId(0, 2, 8);
        if (floor == 1) return roomId(1, 0, 0);
        return exitRoom;
    }

    // compass direction of a neighbouring room, as drawn on the map
    string directionName(int from, int to) {
        if (floorOf(to) > floorOf(from)) return "Ladder up";
        if (floorOf(to) < floorOf(from)) return "Ladder down";
        if (rowOf(to) < rowOf(from)) return "North";
        if (rowOf(to) > rowOf(from)) return "South";
        return colOf(to) > colOf(from) ? "East" : "West";
    }

    bool hasLadder(int id) {
        for (Edge* e = graph.getEdges(id); e != NULL; e = e->next)
            if (e->isLadder) return true;
        return false;
    }

    // short text shown when the player is in a room
    string describe(int id) {
        if (id == startRoom) return "The cell where you woke up. There is no way back.";
        if (id == exitRoom) return "Daylight leaks around the edges of a huge door.";
        if (hasLadder(id)) return "An iron ladder is bolted to the wall.";
        static const char* text[FLOORS][5] = {
            { "Damp stone walls. Water drips somewhere ahead.",
              "A dead torch hangs from a rusty bracket.",
              "Old straw covers the floor. Something has nested here.",
              "Moss grows thick between the cracked tiles.",
              "A narrow passage that smells of wet earth." },
            { "Broken weapon racks line an abandoned guard room.",
              "Thick webs stretch across the ceiling.",
              "Claw marks run along the walls.",
              "A collapsed table and scattered bones.",
              "The air turns cold and very still." },
            { "Black stone, polished like a mirror.",
              "Faded banners of a forgotten king.",
              "Scorch marks spread across the floor.",
              "You hear slow, heavy breathing far away.",
              "A faint draught: fresh air cannot be far." }
        };
        return text[floorOf(id)][(id * 3 + rowOf(id)) % 5];
    }

    // draws one floor, P = player, S = start, L = ladder, E = exit, . = visited
    void printFloor(int f, int playerRoom) {
        cout << "\n===== FLOOR " << f + 1 << " =====\n";
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                int id = layout[f][r][c];
                char sym = ' ';
                if (rooms[id].visited) sym = '.';
                if (id == startRoom) sym = 'S';
                if (id == exitRoom) sym = 'E';
                if ((f == 0 && r == 2 && c == 8) || (f == 1 && r == 0 && c == 0)) sym = 'L';
                if ((f == 1 && r == 2 && c == 8) || (f == 2 && r == 0 && c == 0)) sym = 'L';
                if (id == playerRoom) sym = 'P';
                cout << "[" << sym << "]";
                if (c < COLS - 1) cout << "-";
            }
            cout << "   rooms " << layout[f][r][0] << "-" << layout[f][r][COLS - 1] << "\n";
            if (r < ROWS - 1) {
                // print | under the columns that have a vertical corridor
                for (int c = 0; c < COLS; c++) {
                    if (graph.hasEdge(layout[f][r][c], layout[f][r + 1][c])) cout << " | ";
                    else cout << "   ";
                    cout << " ";
                }
                cout << "\n";
            }
        }
        cout << "P you  . explored  S start  L ladder  E exit\n";
    }
};