#pragma once
#include <iostream>
using namespace std;

const int TOTAL_ROOMS = 81;

// one edge = one corridor or ladder leading to another room
struct Edge {
    int to;
    bool isLadder;
    Edge* next;
    Edge(int t, bool l) { to = t; isLadder = l; next = NULL; }
};

// graph using adjacency list (array of linked lists)
class Graph {
    Edge* adj[TOTAL_ROOMS];
public:
    Graph() {
        for (int i = 0; i < TOTAL_ROOMS; i++) adj[i] = NULL;
    }

    ~Graph() {
        for (int i = 0; i < TOTAL_ROOMS; i++) {
            Edge* cur = adj[i];
            while (cur != NULL) {
                Edge* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
    }

    // add at the front of the list, O(1)
    void addOneWay(int from, int to, bool ladder) {
        Edge* e = new Edge(to, ladder);
        e->next = adj[from];
        adj[from] = e;
    }

    // corridors and ladders both work in both directions
    void addEdge(int a, int b, bool ladder) {
        addOneWay(a, b, ladder);
        addOneWay(b, a, ladder);
    }

    bool hasEdge(int a, int b) {
        for (Edge* cur = adj[a]; cur != NULL; cur = cur->next)
            if (cur->to == b) return true;
        return false;
    }

    Edge* getEdges(int room) { return adj[room]; }
};
