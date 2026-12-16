#pragma once
#include <iostream>
using namespace std;

// doubly linked list: every room the player enters is added at the tail,
// so we can print the path forward (start -> now) and backward (now -> start)
struct HistNode {
    int room;
    HistNode* prev;
    HistNode* next;
    HistNode(int r) { room = r; prev = NULL; next = NULL; }
};

class VisitHistory {
    HistNode* head;
    HistNode* tail;
    int size;
public:
    VisitHistory() { head = NULL; tail = NULL; size = 0; }

    ~VisitHistory() {
        while (head != NULL) {
            HistNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // add at the tail, O(1) because we keep a tail pointer
    void record(int room) {
        HistNode* node = new HistNode(room);
        if (tail == NULL) {
            head = tail = node;
        }
        else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        size++;
    }

    // oldest room first, O(n)
    void showForward() {
        cout << "Forward (start -> now):\n  ";
        int c = 0;
        for (HistNode* cur = head; cur != NULL; cur = cur->next) {
            cout << cur->room;
            if (cur->next != NULL) cout << " -> ";
            if (++c % 10 == 0 && cur->next != NULL) cout << "\n  ";
        }
        cout << "\n";
    }

    // newest room first, uses the prev pointers, O(n)
    void showBackward() {
        cout << "Backward (now -> start):\n  ";
        int c = 0;
        for (HistNode* cur = tail; cur != NULL; cur = cur->prev) {
            cout << cur->room;
            if (cur->prev != NULL) cout << " -> ";
            if (++c % 10 == 0 && cur->prev != NULL) cout << "\n  ";
        }
        cout << "\n";
    }

    int getSize() { return size; }
    HistNode* getHead() { return head; }     // used by the save system
};
