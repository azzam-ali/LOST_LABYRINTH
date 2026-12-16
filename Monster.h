#pragma once
#include "Item.h"

// ---------------------------------------------------------------
//  Monster.h
//  MonsterType     = the permanent record stored in the AVL tree
//                    (one per kind of monster, never changes)
//  MonsterInstance = one actual monster met in a room. It only keeps
//                    the type id + its own current health, so two
//                    Goblins fight independently of each other.
// ---------------------------------------------------------------

struct MonsterType {
    int id;
    string name;
    int health;          // starting health of this kind of monster
    int attack;          // damage per hit
    int weakness;        // Element that deals bonus damage
    int resistance;      // Element that deals reduced damage
    string description;

    MonsterType() {
        id = -1; health = 0; attack = 0;
        weakness = ELEM_NONE; resistance = ELEM_NONE;
    }
    MonsterType(int i, string n, int hp, int atk, int weak, int res, string d) {
        id = i; name = n; health = hp; attack = atk;
        weakness = weak; resistance = res; description = d;
    }

    void print() {
        cout << "  #" << id << "  " << name << "\n"
             << "     Health: " << health << "   Attack: " << attack << "\n"
             << "     Weak to: " << elementName(weakness)
             << "   Resists: " << elementName(resistance) << "\n"
             << "     " << description << "\n";
    }
};

struct MonsterInstance {
    int typeId;
    int currentHealth;
    int maxHealth;

    MonsterInstance() { typeId = -1; currentHealth = 0; maxHealth = 0; }
    MonsterInstance(const MonsterType& t) {
        typeId = t.id;
        currentHealth = maxHealth = t.health;
    }

    bool isAlive() { return currentHealth > 0; }

    void takeDamage(int dmg) {
        if (dmg < 0) dmg = 0;
        currentHealth -= dmg;
        if (currentHealth < 0) currentHealth = 0;
    }
};
