#pragma once
// array based queue (circular), used by BFS
const int QUEUE_SIZE = 100;

class ArrayQueue {
    int data[QUEUE_SIZE];
    int front, rear, count;
public:
    ArrayQueue() { front = 0; rear = -1; count = 0; }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == QUEUE_SIZE; }

    // add at the rear, O(1)
    bool enqueue(int x) {
        if (isFull()) return false;
        rear = (rear + 1) % QUEUE_SIZE;   // wrap around so no shifting is needed
        data[rear] = x;
        count++;
        return true;
    }

    // remove from the front, O(1)
    int dequeue() {
        if (isEmpty()) return -1;
        int x = data[front];
        front = (front + 1) % QUEUE_SIZE;
        count--;
        return x;
    }
};
