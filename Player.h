#pragma once
#include "Inventory.h"

// ---------------------------------------------------------------
//  Player.h : the player character
// ---------------------------------------------------------------

class Player {
public:
    string name;
    int health;
    int maxHealth;
    int baseAttack;        // bare-hand damage, weapon power is added on top
    bool hasMap;           // true once a map room has been found
    Inventory inventory;

    // statistics (used later for the leaderboard / sorting)
    int monstersKilled;
    int roomsExplored;
    int damageDealt;
    int potionsUsed;

    Player(string n = "Hero") {
        name = n;
        maxHealth = 100;
        health = maxHealth;
        baseAttack = 5;
        hasMap = false;
        monstersKilled = 0;
        roomsExplored = 0;
        damageDealt = 0;
        potionsUsed = 0;
    }

    bool isAlive() { return health > 0; }

    // Starting kit: weapons are available from the beginning
    void giveStartingKit() {
        inventory.addItem(1);       // Rusty Sword
        inventory.addItem(2);       // Fire Torch
        inventory.addItem(3);       // Frost Dagger
        inventory.addItem(4);       // Holy Mace
        inventory.addItem(5);       // Venom Blade
        inventory.addItem(6);       // Thunder Staff
        inventory.addItem(10, 2);   // 2 small potions
        inventory.addItem(11, 1);   // 1 large potion
    }

    void takeDamage(int dmg) {
        if (dmg < 0) dmg = 0;
        health -= dmg;
        if (health < 0) health = 0;
    }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
    }

    // Use a potion from the inventory. Returns true if it was used.
    bool usePotion(int itemId, ItemHashTable& table) {
        Item* it = table.find(itemId);
        if (it == NULL || it->type != ITEM_POTION) return false;
        if (!inventory.removeItem(itemId)) return false;
        int before = health;
        heal(it->power);
        potionsUsed++;
        cout << "You use " << it->name << " and recover " << (health - before) << " HP.\n";
        return true;
    }

    // "Quick heal": the smallest potion that fills the missing HP, so big
    // potions are not wasted. If none is big enough, the biggest one. O(n)
    bool quickHeal(ItemHashTable& table) {
        if (health == maxHealth) { cout << "You are already at full health.\n"; return false; }
        int missing = maxHealth - health;
        Item* best = NULL;
        for (InvNode* cur = inventory.getHead(); cur != NULL; cur = cur->next) {
            Item* it = table.find(cur->itemId);
            if (it == NULL || it->type != ITEM_POTION) continue;
            if (best == NULL) best = it;
            else if (best->power < missing) { if (it->power > best->power) best = it; }
            else if (it->power >= missing && it->power < best->power) best = it;
        }
        if (best == NULL) { cout << "You have no potions!\n"; return false; }
        return usePotion(best->id, table);
    }

    int countPotions(ItemHashTable& table) {
        int total = 0;
        for (InvNode* cur = inventory.getHead(); cur != NULL; cur = cur->next) {
            Item* it = table.find(cur->itemId);
            if (it != NULL && it->type == ITEM_POTION) total += cur->quantity;
        }
        return total;
    }

    // Damage dealt by one attack with the given weapon (-1 = bare hands).
    //  weakness hit    -> x2 (bonus damage)
    //  resistance hit  -> half damage
    // The combat code passes the monster's weakness/resistance in.
    int calcAttackDamage(int weaponId, ItemHashTable& table, int weakness, int resistance) {
        int dmg = baseAttack;
        if (weaponId != -1) {
            Item* w = table.find(weaponId);
            if (w != NULL && w->type == ITEM_WEAPON) {
                dmg += w->power;
                if (w->element != ELEM_NONE) {
                    if (w->element == weakness)        dmg *= 2;
                    else if (w->element == resistance) dmg /= 2;
                }
            }
        }
        return dmg;
    }

    // [#####-----] 50/100
    void printHealthBar() {
        int filled = (health * 20) / maxHealth;
        if (health > 0 && filled == 0) filled = 1;
        cout << "[";
        for (int i = 0; i < 20; i++) cout << (i < filled ? '#' : '-');
        cout << "] " << health << "/" << maxHealth;
    }

    void printStatus(ItemHashTable& table) {
        cout << "\n=========== " << name << " ===========\n";
        cout << "  HP     : "; printHealthBar(); cout << "\n";
        cout << "  Attack : " << baseAttack << " (+ weapon)\n";
        cout << "  Map    : " << (hasMap ? "found (DFS/BFS available)" : "not found yet") << "\n";
        cout << "  Kills  : " << monstersKilled
            << "   Rooms explored: " << roomsExplored << "\n";
        inventory.display(table);
    }

    // file handling hooks (used by the save/load system)
    void save(ostream& out) {
        out << name << "\n"
            << health << " " << maxHealth << " " << baseAttack << " " << hasMap << " "
            << monstersKilled << " " << roomsExplored << " " << damageDealt << " " << potionsUsed << "\n";
        inventory.save(out);
    }

    void load(istream& in) {
        getline(in >> ws, name);          // a whole line, so spaces are allowed
        if (!name.empty() && name[name.size() - 1] == '\r') name.erase(name.size() - 1);
        in >> health >> maxHealth >> baseAttack >> hasMap
            >> monstersKilled >> roomsExplored >> damageDealt >> potionsUsed;
        inventory.load(in);
    }
};

