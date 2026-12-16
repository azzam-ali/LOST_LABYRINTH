#pragma once
#include <iostream>
#include <string>
using namespace std;

// ---------------------------------------------------------------
//  Item.h : item records + hash table (array + linked-list chaining)
//  Every item in the game has a unique ID. The hash table is the
//  "item database": the inventory only stores item IDs and looks up
//  the full details here in O(1) average time.
// ---------------------------------------------------------------

enum ItemType { ITEM_WEAPON = 1, ITEM_POTION = 2, ITEM_MAP = 3, ITEM_MISC = 4 };

// Damage element. A monster's weakness / resistance uses the same values.
enum Element {
    ELEM_NONE = 0, ELEM_FIRE = 1, ELEM_ICE = 2, ELEM_HOLY = 3,
    ELEM_POISON = 4, ELEM_LIGHTNING = 5
};

inline string elementName(int e) {
    switch (e) {
    case ELEM_FIRE:      return "Fire";
    case ELEM_ICE:       return "Ice";
    case ELEM_HOLY:      return "Holy";
    case ELEM_POISON:    return "Poison";
    case ELEM_LIGHTNING: return "Lightning";
    default:             return "None";
    }
}

inline string itemTypeName(int t) {
    switch (t) {
    case ITEM_WEAPON: return "Weapon";
    case ITEM_POTION: return "Potion";
    case ITEM_MAP:    return "Map";
    default:          return "Misc";
    }
}

// One item type. power = damage for weapons, HP restored for potions.
struct Item {
    int id;
    string name;
    int type;
    int power;
    int element;
    string description;

    Item() { id = -1; type = ITEM_MISC; power = 0; element = ELEM_NONE; }
    Item(int i, string n, int t, int p, int e, string d) {
        id = i; name = n; type = t; power = p; element = e; description = d;
    }
};

// chain node
struct HashNode {
    Item item;
    HashNode* next;
    HashNode(const Item& it) { item = it; next = NULL; }
};

// Hash table: array of linked lists. hash(id) = id % SIZE.
// SIZE is prime to spread the ids evenly.
// insert / find / remove : O(1) average, O(n) worst case (all in one chain)
class ItemHashTable {
    static const int SIZE = 17;
    HashNode* table[SIZE];
    int count;

    int hashFunc(int id) { return (id % SIZE + SIZE) % SIZE; }   // never negative

public:
    ItemHashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = NULL;
        count = 0;
    }

    ~ItemHashTable() {
        for (int i = 0; i < SIZE; i++) {
            HashNode* cur = table[i];
            while (cur != NULL) {
                HashNode* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
    }

    int size() { return count; }

    // returns false if the id already exists
    bool insert(const Item& item) {
        if (find(item.id) != NULL) return false;
        int idx = hashFunc(item.id);
        HashNode* node = new HashNode(item);
        node->next = table[idx];          // insert at the head of the chain
        table[idx] = node;
        count++;
        return true;
    }

    // returns pointer to the stored item, or NULL if not found
    Item* find(int id) {
        for (HashNode* cur = table[hashFunc(id)]; cur != NULL; cur = cur->next)
            if (cur->item.id == id) return &cur->item;
        return NULL;
    }

    bool remove(int id) {
        int idx = hashFunc(id);
        HashNode* cur = table[idx];
        HashNode* prev = NULL;
        while (cur != NULL) {
            if (cur->item.id == id) {
                if (prev == NULL) table[idx] = cur->next;
                else prev->next = cur->next;
                delete cur;
                count--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // all items the game knows about
    void loadDefaults() {
        // weapons (id 1-9)
        insert(Item(1, "Rusty Sword", ITEM_WEAPON, 8, ELEM_NONE, "A dull blade. Reliable, never special."));
        insert(Item(2, "Fire Torch", ITEM_WEAPON, 6, ELEM_FIRE, "Burns things that fear flame."));
        insert(Item(3, "Frost Dagger", ITEM_WEAPON, 7, ELEM_ICE, "Cold to the touch."));
        insert(Item(4, "Holy Mace", ITEM_WEAPON, 9, ELEM_HOLY, "Blessed. Undead hate it."));
        insert(Item(5, "Venom Blade", ITEM_WEAPON, 7, ELEM_POISON, "Coated in green poison."));
        insert(Item(6, "Thunder Staff", ITEM_WEAPON, 8, ELEM_LIGHTNING, "Crackles with electricity."));
        // potions (id 10-19)
        insert(Item(10, "Small Health Potion", ITEM_POTION, 25, ELEM_NONE, "Restores 25 HP."));
        insert(Item(11, "Large Health Potion", ITEM_POTION, 50, ELEM_NONE, "Restores 50 HP."));
        insert(Item(12, "Bandage", ITEM_POTION, 15, ELEM_NONE, "Restores 15 HP."));
        // maps (id 20-29)
        insert(Item(20, "Ancient Map", ITEM_MAP, 0, ELEM_NONE, "Unlocks DFS exploration and BFS shortest route."));
    }

    // debug / admin view of the whole table
    void printAll() {
        cout << "--- Item database (" << count << " items) ---\n";
        for (int i = 0; i < SIZE; i++)
            for (HashNode* cur = table[i]; cur != NULL; cur = cur->next)
                cout << "  [bucket " << i << "] #" << cur->item.id << " " << cur->item.name << "\n";
    }
};

