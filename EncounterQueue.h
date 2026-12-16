#pragma once
#include "Monster.h"

// linked list based queue: monsters waiting to join the fight (first come, first served)
struct QNode {
    MonsterInstance monster;
    QNode* next;
    QNode(const MonsterInstance& m) { monster = m; next = NULL; }
};

class EncounterQueue {
    QNode* front;
    QNode* rear;
    int count;
public:
    EncounterQueue() { front = NULL; rear = NULL; count = 0; }

    ~EncounterQueue() {
        while (front != NULL) {
            QNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    bool isEmpty() { return front == NULL; }
    int size() { return count; }

    // add at the rear, O(1) because we keep a rear pointer
    void enqueue(const MonsterInstance& m) {
        QNode* node = new QNode(m);
        if (rear == NULL) front = rear = node;
        else { rear->next = node; rear = node; }
        count++;
    }

    // remove from the front, O(1). Returns false if the queue is empty.
    bool dequeue(MonsterInstance& out) {
        if (front == NULL) return false;
        QNode* temp = front;
        out = temp->monster;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        count--;
        return true;
    }
};