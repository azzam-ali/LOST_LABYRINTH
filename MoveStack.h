#pragma once
// array based stack, stores the rooms the player came from (for undo)
const int STACK_SIZE = 100;

class MoveStack {
    int data[STACK_SIZE];
    int top;
public:
    MoveStack() { top = -1; }

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == STACK_SIZE - 1; }

    // used by the save system: items from bottom (0) to top
    int size() { return top + 1; }
    int get(int i) { return data[i]; }

    void push(int room) {
        if (isFull()) {
            // stack full, throw away the oldest move
            for (int i = 0; i < top; i++) data[i] = data[i + 1];
            top--;
        }
        data[++top] = room;
    }

    int pop() {
        if (isEmpty()) return -1;
        return data[top--];
    }
};
