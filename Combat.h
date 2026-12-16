#pragma once
#include "Player.h"
#include "Monster.h"
#include "AVLTree.h"
#include "EncounterQueue.h"
#include "MonsterRing.h"
#include "CombatLog.h"
#include "Input.h"

// [#####-----] 12/30
void printMonsterBar(MonsterInstance& m) {
    int filled = (m.currentHealth * 10) / m.maxHealth;
    if (m.currentHealth > 0 && filled == 0) filled = 1;
    cout << "[";
    for (int i = 0; i < 10; i++) cout << (i < filled ? '#' : '-');
    cout << "] " << m.currentHealth << "/" << m.maxHealth;
}

// shows every monster in the circle, the queue size and the player's health
void showFight(Player& player, MonsterRing& ring, EncounterQueue& pending,
    AVLTree& db, ItemHashTable& items) {
    cout << "\n=========== COMBAT ===========\n";
    for (int i = 0; i < ring.size(); i++) {
        RingNode* node = ring.getAt(i);
        MonsterType* t = db.search(node->monster.typeId);     // AVL tree lookup by id
        if (t == NULL) continue;
        cout << "  " << i + 1 << ". " << t->name << "  ";
        printMonsterBar(node->monster);
        cout << "\n     Weak to: " << elementName(t->weakness)
            << "   Resists: " << elementName(t->resistance);
        if (node == ring.getCurrent()) cout << "   <- attacks next";
        cout << "\n";
        // does the player own a weapon of the weakness element?
        int w = player.inventory.findWeaponByElement(t->weakness, items);
        if (w != -1) cout << "     Tip: your " << items.find(w)->name << " is perfect against it!\n";
    }
    if (pending.size() > 0) cout << "  (" << pending.size() << " more waiting in the dark)\n";
    cout << "  You: "; player.printHealthBar(); cout << "\n";
}

// lists the weapons in the inventory, returns the chosen item id (-1 = bare hands)
int chooseWeapon(Player& player, ItemHashTable& items, MonsterType* t) {
    int ids[20];
    int n = 0;
    cout << "Choose a weapon:\n";
    for (InvNode* cur = player.inventory.getHead(); cur != NULL && n < 20; cur = cur->next) {
        Item* it = items.find(cur->itemId);
        if (it != NULL && it->type == ITEM_WEAPON) {
            ids[n] = it->id;
            n++;
            cout << "  " << n << ". " << it->name << " (dmg " << it->power
                << ", " << elementName(it->element) << ")";
            if (it->element != ELEM_NONE && it->element == t->weakness) cout << "  <-- WEAKNESS!";
            else if (it->element != ELEM_NONE && it->element == t->resistance) cout << "  (resisted)";
            cout << "\n";
        }
    }
    cout << "  0. Bare hands\nChoice: ";
    int c = readInt();
    while (c < 0 || c > n) {              // a typo must not waste the turn
        cout << "Choose 0-" << n << ": ";
        c = readInt();
    }
    return c == 0 ? -1 : ids[c - 1];
}

// Runs one whole fight. Returns true if the player survived.
//  queue        -> monsters of the room waiting to join
//  circular list-> the (max 2) monsters fighting now, they attack in turns
//  stack        -> log of every action
bool runCombat(Player& player, ItemHashTable& items, AVLTree& db, int monsterIds[], int count) {
    EncounterQueue pending;
    MonsterRing ring;
    CombatLog log;

    // 1) every monster of the room is looked up in the AVL tree and queued
    for (int i = 0; i < count; i++) {
        MonsterType* t = db.search(monsterIds[i]);
        if (t == NULL) continue;
        pending.enqueue(MonsterInstance(*t));                  // own health per instance
    }

    // 2) the first two in the queue step into the circle
    MonsterInstance temp;
    while (ring.size() < 2 && pending.dequeue(temp)) ring.add(temp);

    cout << "\n!!! " << (count > 1 ? "MONSTERS BLOCK" : "A MONSTER BLOCKS") << " YOUR WAY !!!\n";
    for (int i = 0; i < count; i++) {
        MonsterType* t = db.search(monsterIds[i]);
        if (t != NULL) cout << "  " << t->name << " - " << t->description << "\n";
    }

    while (player.isAlive() && ring.size() > 0) {
        showFight(player, ring, pending, db, items);
        cout << "  1. Attack\n  2. Drink a potion (" << player.countPotions(items)
             << " left)\n  3. Combat log\nChoice: ";
        int c = readInt();
        bool turnUsed = false;

        if (c == 1) {
            int target = 1;
            if (ring.size() > 1) {
                cout << "Attack which monster (1-" << ring.size() << ")? ";
                target = readInt();
            }
            if (target < 1 || target > ring.size()) { cout << "Invalid target.\n"; continue; }


            RingNode* node = ring.getAt(target - 1);
            MonsterType* t = db.search(node->monster.typeId);
            int w = chooseWeapon(player, items, t);
            int dmg = player.calcAttackDamage(w, items, t->weakness, t->resistance);

            int before = node->monster.currentHealth;
            node->monster.takeDamage(dmg);
            player.damageDealt += before - node->monster.currentHealth;   // no overkill

            string wname = "bare hands";
            cout << "You hit " << t->name << " for " << dmg << " damage!";
            if (w != -1) {
                Item* wi = items.find(w);
                wname = wi->name;
                if (wi->element != ELEM_NONE && wi->element == t->weakness) cout << " SUPER EFFECTIVE!";
                else if (wi->element != ELEM_NONE && wi->element == t->resistance) cout << " (resisted)";
            }
            cout << "\n";
            log.push("You hit " + t->name + " with " + wname + " for " + to_string(dmg));
            turnUsed = true;

            if (!node->monster.isAlive()) {
                cout << t->name << " is defeated!\n";
                log.push(t->name + " was defeated");
                player.monstersKilled++;
                ring.remove(node);                      // leaves the circle
                if (pending.dequeue(temp)) {            // next one in the queue joins
                    ring.add(temp);
                    cout << "Another monster steps out of the shadows!\n";
                    log.push("Another monster joined the fight");
                }
            }
        }
        else if (c == 2) {
            if (player.quickHeal(items)) {
                log.push("You drank a potion");
                turnUsed = true;
            }
        }
        else if (c == 3) log.showRecent(10);
        else cout << "Invalid choice.\n";

        // the monster whose turn it is attacks, then the turn passes on
        if (turnUsed && ring.size() > 0) {
            RingNode* attacker = ring.getCurrent();
            MonsterType* t = db.search(attacker->monster.typeId);
            player.takeDamage(t->attack);
            cout << t->name << " hits you for " << t->attack << " damage!\n";
            log.push(t->name + " hit you for " + to_string(t->attack));
            ring.advance();
        }
    }

    if (!player.isAlive()) {
        cout << "\nThe darkness takes you...\n";
        log.showRecent(5);
        return false;
    }
    cout << "\nThe room is quiet again. You won!\n";
    log.showRecent(5);
    return true;
}