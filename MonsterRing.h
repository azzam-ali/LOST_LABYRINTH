#pragma once
#include "Monster.h"

// circular singly linked list: the monsters that are fighting right now.
// "current" points to the monster whose turn it is to attack, and moving
// it forward wraps around the circle, so the monsters take turns.
struct RingNode {
    MonsterInstance monster;
    RingNode* next;
    RingNode(const MonsterInstance& m) { monster = m; next = NULL; }
};

class MonsterRing {
    RingNode* tail;       // tail->next is the head, so the list is a circle
    RingNode* current;    // whose turn it is
    int count;
public:
    MonsterRing() { tail = NULL; current = NULL; count = 0; }

    ~MonsterRing() {
        if (tail == NULL) return;
        RingNode* cur = tail->next;
        tail->next = NULL;              // break the circle first
        while (cur != NULL) {
            RingNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }

    int size() { return count; }
    RingNode* getCurrent() { return current; }

    // add at the tail, O(1)
    void add(const MonsterInstance& m) {
        RingNode* node = new RingNode(m);
        if (tail == NULL) {
            node->next = node;          // one node points to itself
            tail = node;
            current = node;
        }
        else {
            node->next = tail->next;    // new node points to the head
            tail->next = node;
            tail = node;
        }
        count++;
    }

    // pass the turn to the next monster (wraps around), O(1)
    void advance() {
        if (current != NULL) current = current->next;
    }

    // node at position i (0 = head), O(n)
    RingNode* getAt(int i) {
        if (tail == NULL || i < 0 || i >= count) return NULL;
        RingNode* cur = tail->next;
        for (int k = 0; k < i; k++) cur = cur->next;
        return cur;
    }

    // remove one node from the circle, O(n) because we must find the previous node
    void remove(RingNode* target) {
        if (tail == NULL || target == NULL) return;

        RingNode* prev = tail;
        RingNode* cur = tail->next;
        for (int k = 0; k < count && cur != target; k++) {
            prev = cur;
            cur = cur->next;
        }
        if (cur != target) return;      // not in this list

        if (count == 1) {               // last monster
            delete cur;
            tail = NULL;
            current = NULL;
            count = 0;
            return;
        }
        prev->next = cur->next;         // skip over it
        if (cur == tail) tail = prev;
        if (cur == current) current = cur->next;   // the turn moves on
        delete cur;
        count--;
    }
};