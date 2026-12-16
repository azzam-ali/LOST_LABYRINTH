#pragma once
#include "Item.h"

// ---------------------------------------------------------------
//  Inventory.h : player inventory as a SINGLY LINKED LIST
//  Each node holds an item id + quantity (stackable). Full item info
//  (name, power, element...) is looked up in the ItemHashTable.
// ---------------------------------------------------------------

struct InvNode {
    int itemId;
    int quantity;
    InvNode* next;
    InvNode(int id, int q) { itemId = id; quantity = q; next = NULL; }
};

class Inventory {
    InvNode* head;
    int nodeCount;          // number of distinct items

    InvNode* findNode(int itemId) {
        for (InvNode* cur = head; cur != NULL; cur = cur->next)
            if (cur->itemId == itemId) return cur;
        return NULL;
    }

    // ordering used by insertion sort
    bool comesBefore(InvNode* a, InvNode* b, ItemHashTable& table, bool byPower) {
        Item* ia = table.find(a->itemId);
        Item* ib = table.find(b->itemId);
        string na = ia ? ia->name : "";
        string nb = ib ? ib->name : "";
        if (byPower) {
            // weapons first, then potions, then the rest
            int ta = ia ? ia->type : ITEM_MISC;
            int tb = ib ? ib->type : ITEM_MISC;
            if (ta != tb) return ta < tb;
            int pa = ia ? ia->power : 0;
            int pb = ib ? ib->power : 0;
            if (pa != pb) return pa > pb;     // strongest first
        }
        return na < nb;
    }

public:
    Inventory() { head = NULL; nodeCount = 0; }

    ~Inventory() { clear(); }

    void clear() {
        while (head != NULL) {
            InvNode* temp = head;
            head = head->next;
            delete temp;
        }
        nodeCount = 0;
    }

    bool isEmpty() { return head == NULL; }
    int distinctItems() { return nodeCount; }
    InvNode* getHead() { return head; }      // for save-file code

    // add qty copies of an item. O(n): has to search for an existing stack
    void addItem(int itemId, int qty = 1) {
        InvNode* node = findNode(itemId);
        if (node != NULL) { node->quantity += qty; return; }
        // new item: append at the tail so the order stays "order found"
        InvNode* fresh = new InvNode(itemId, qty);
        if (head == NULL) head = fresh;
        else {
            InvNode* cur = head;
            while (cur->next != NULL) cur = cur->next;
            cur->next = fresh;
        }
        nodeCount++;
    }

    // remove qty copies. Deletes the node when quantity hits 0. O(n)
    bool removeItem(int itemId, int qty = 1) {
        InvNode* cur = head;
        InvNode* prev = NULL;
        while (cur != NULL && cur->itemId != itemId) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL || cur->quantity < qty) return false;
        cur->quantity -= qty;
        if (cur->quantity == 0) {
            if (prev == NULL) head = cur->next;
            else prev->next = cur->next;
            delete cur;
            nodeCount--;
        }
        return true;
    }

    bool hasItem(int itemId) { return findNode(itemId) != NULL; }

    int getQuantity(int itemId) {
        InvNode* n = findNode(itemId);
        return n ? n->quantity : 0;
    }

    // Weapon in the inventory with the given element (used for monster
    // weaknesses). Returns the item id of the strongest match, or -1.
    int findWeaponByElement(int element, ItemHashTable& table) {
        int bestId = -1, bestPower = -1;
        for (InvNode* cur = head; cur != NULL; cur = cur->next) {
            Item* it = table.find(cur->itemId);
            if (it && it->type == ITEM_WEAPON && it->element == element && it->power > bestPower) {
                bestPower = it->power;
                bestId = it->id;
            }
        }
        return bestId;
    }

    // Strongest weapon overall, or -1
    int findBestWeapon(ItemHashTable& table) {
        int bestId = -1, bestPower = -1;
        for (InvNode* cur = head; cur != NULL; cur = cur->next) {
            Item* it = table.find(cur->itemId);
            if (it && it->type == ITEM_WEAPON && it->power > bestPower) {
                bestPower = it->power;
                bestId = it->id;
            }
        }
        return bestId;
    }

    // Insertion sort on the linked list (re-links nodes, no copying).
    // byPower = true  -> weapons by damage, then potions by healing
    // byPower = false -> alphabetical by name
    // O(n^2) worst case, O(n) if already sorted
    void insertionSort(ItemHashTable& table, bool byPower) {
        InvNode* sorted = NULL;
        InvNode* cur = head;
        while (cur != NULL) {
            InvNode* nxt = cur->next;
            if (sorted == NULL || comesBefore(cur, sorted, table, byPower)) {
                cur->next = sorted;
                sorted = cur;
            }
            else {
                InvNode* p = sorted;
                while (p->next != NULL && !comesBefore(cur, p->next, table, byPower))
                    p = p->next;
                cur->next = p->next;
                p->next = cur;
            }
            cur = nxt;
        }
        head = sorted;
    }

    // numbered list. Item numbers match the order shown.
    void display(ItemHashTable& table) {
        cout << "\n----------- INVENTORY -----------\n";
        if (head == NULL) { cout << "  (empty)\n"; }
        int n = 1;
        for (InvNode* cur = head; cur != NULL; cur = cur->next, n++) {
            Item* it = table.find(cur->itemId);
            if (it == NULL) continue;
            cout << "  " << n << ". " << it->name << " x" << cur->quantity
                << "  [" << itemTypeName(it->type) << "]";
            if (it->type == ITEM_WEAPON)
                cout << " dmg " << it->power << ", " << elementName(it->element);
            else if (it->type == ITEM_POTION)
                cout << " heals " << it->power;
            cout << "\n";
        }
        cout << "---------------------------------\n";
    }

    // returns the item id at position n (1-based) or -1
    int idAtPosition(int n) {
        int i = 1;
        for (InvNode* cur = head; cur != NULL; cur = cur->next, i++)
            if (i == n) return cur->itemId;
        return -1;
    }

    // simple save format: <count> then "<itemId> <quantity>" per line
    void save(ostream& out) {
        out << nodeCount << "\n";
        for (InvNode* cur = head; cur != NULL; cur = cur->next)
            out << cur->itemId << " " << cur->quantity << "\n";
    }

    // a damaged file puts the stream in the fail state
    void load(istream& in) {
        clear();
        int n = 0, id = 0, q = 0;
        if (!(in >> n) || n < 0 || n > 100) { in.setstate(ios::failbit); return; }
        for (int i = 0; i < n; i++) {
            if (!(in >> id >> q) || q <= 0) { in.setstate(ios::failbit); return; }
            addItem(id, q);
        }
    }
};

