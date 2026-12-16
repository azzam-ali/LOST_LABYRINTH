#pragma once
#include "Dungeon.h"
#include "ArrayQueue.h"

// ---------- DFS (recursive) : one floor, or floor = -1 for all 81 rooms ----------
// seen[] stops us from visiting a room twice, order[] stores the visit order
void dfsVisit(Dungeon& d, int room, int floor, bool seen[], int order[], int& count) {
    seen[room] = true;
    order[count] = room;
    count++;
    for (Edge* e = d.graph.getEdges(room); e != NULL; e = e->next) {
        if ((floor == -1 || d.floorOf(e->to) == floor) && !seen[e->to])
            dfsVisit(d, e->to, floor, seen, order, count);   // go deeper first
    }
}

void showDFS(Dungeon& d, int start, bool allFloors) {
    bool seen[TOTAL_ROOMS];
    int order[TOTAL_ROOMS];
    int count = 0;
    for (int i = 0; i < TOTAL_ROOMS; i++) seen[i] = false;

    dfsVisit(d, start, allFloors ? -1 : d.floorOf(start), seen, order, count);

    cout << "\n--- MAP: DFS exploration order (" << (allFloors ? "all floors" : "this floor") << ") ---\n  ";
    for (int i = 0; i < count; i++) {
        cout << order[i];
        if (i < count - 1) cout << " -> ";
        if ((i + 1) % 9 == 0 && i < count - 1) cout << "\n  ";
    }
    cout << "\n(" << count << " rooms reachable " << (allFloors ? "in the whole dungeon" : "on this floor") << ")\n";
}

// ---------- BFS (array queue) : shortest path ----------
// fills path[] with the rooms from start to target, returns how many rooms
int bfsShortestPath(Dungeon& d, int start, int target, int path[]) {
    bool seen[TOTAL_ROOMS];
    int parent[TOTAL_ROOMS];
    for (int i = 0; i < TOTAL_ROOMS; i++) { seen[i] = false; parent[i] = -1; }

    ArrayQueue q;
    seen[start] = true;
    q.enqueue(start);

    while (!q.isEmpty()) {
        int cur = q.dequeue();
        if (cur == target) break;
        for (Edge* e = d.graph.getEdges(cur); e != NULL; e = e->next) {
            if (!seen[e->to]) {
                seen[e->to] = true;
                parent[e->to] = cur;     // remember how we reached this room
                q.enqueue(e->to);
            }
        }
    }
    if (!seen[target]) return 0;

    // walk back from the target using parent[], then reverse
    int temp[TOTAL_ROOMS];
    int len = 0;
    for (int r = target; r != -1; r = parent[r]) temp[len++] = r;
    for (int i = 0; i < len; i++) path[i] = temp[len - 1 - i];
    return len;
}

void showBFS(Dungeon& d, int start) {
    int floor = d.floorOf(start);
    int target = d.targetRoom(floor);
    int path[TOTAL_ROOMS];

    cout << "\n--- MAP: BFS shortest route ---\n";
    if (start == target) {
        cout << (target == d.exitRoom ? "You are standing at the EXIT!\n"
            : "You are at the ladder. Climb it!\n");
        return;
    }
    int len = bfsShortestPath(d, start, target, path);
    if (len == 0) { cout << "No route found.\n"; return; }

    cout << "Target: " << (target == d.exitRoom ? "the EXIT" : "the ladder up")
        << " (room " << target << ")\n  ";
    for (int i = 0; i < len; i++) {
        cout << path[i];
        if (i < len - 1) cout << " -> ";
        if ((i + 1) % 9 == 0 && i < len - 1) cout << "\n  ";
    }
    cout << "\nGo: ";
    for (int i = 1; i < len; i++) {
        cout << d.directionName(path[i - 1], path[i]);
        if (i < len - 1) cout << ", ";
        if (i % 8 == 0 && i < len - 1) cout << "\n    ";
    }
    cout << "\nShortest route: " << len - 1 << " moves.\n";
}