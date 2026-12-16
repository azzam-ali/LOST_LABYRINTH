#pragma once
#include <iostream>
#include <string>
using namespace std;

// linked list based stack: every combat action is pushed on top,
// so the most recent action is always the first one we can read
struct LogNode {
    string text;
    LogNode* next;
    LogNode(string t) { text = t; next = NULL; }
};

class CombatLog {
    LogNode* top;
    int count;
public:
    CombatLog() { top = NULL; count = 0; }

    ~CombatLog() {
        while (top != NULL) pop();
    }

    bool isEmpty() { return top == NULL; }
    int size() { return count; }

    // push on top, O(1)
    void push(string text) {
        LogNode* node = new LogNode(text);
        node->next = top;
        top = node;
        count++;
    }

    // remove the top action, O(1)
    void pop() {
        if (top == NULL) return;
        LogNode* temp = top;
        top = top->next;
        delete temp;
        count--;
    }

    // prints the last n actions, newest first, O(n)
    void showRecent(int n) {
        cout << "\n--- Combat log (newest first) ---\n";
        int shown = 0;
        for (LogNode* cur = top; cur != NULL && shown < n; cur = cur->next, shown++)
            cout << "  - " << cur->text << "\n";
        if (shown == 0) cout << "  (nothing yet)\n";
    }
};
