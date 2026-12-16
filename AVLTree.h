#pragma once
#include "Monster.h"

// ---------------------------------------------------------------
//  AVLTree.h : self-balancing binary search tree of MonsterType
//  Key = monster id. After every insert / delete the tree rebalances
//  itself, so its height stays O(log n).
//
//  Time complexity (n = number of monster types):
//    insert, search, remove : O(log n)   (height is always <= 1.44 log2 n)
//    height, balance factor : O(1)       (height is stored in each node)
//    inorder / preorder / postorder : O(n)
//    rotations : O(1)
//  A plain BST would degrade to O(n) when ids are inserted in order.
// ---------------------------------------------------------------

struct AVLNode {
    MonsterType data;
    AVLNode* left;
    AVLNode* right;
    int height;                 // height of the subtree rooted here (leaf = 1)

    AVLNode(const MonsterType& m) {
        data = m;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVLTree {
    AVLNode* root;
    int count;
    bool verbose;               // print a message every time a rotation happens
    int rotations;              // how many rotations have been done in total
    int printed;                // helper for line breaks in traversals

    // ---------- height and balance factor ----------
    int height(AVLNode* n) { return n ? n->height : 0; }

    // balance factor = height(left) - height(right); must stay in -1..1
    int balanceFactor(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }

    void updateHeight(AVLNode* n) {
        int hl = height(n->left), hr = height(n->right);
        n->height = 1 + (hl > hr ? hl : hr);
    }

    void log(const char* msg, AVLNode* n) {
        rotations++;
        if (verbose) cout << "    [rotation] " << msg << " at node " << n->data.id << "\n";
    }

    // ---------- single rotations (the building blocks) ----------
    // rotateRight(y): y's left child x becomes the new subtree root,
    // x's old right subtree B becomes y's left subtree, y becomes x's right child.
    // rotateLeft is the mirror image.
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;                 // x is the new root of this subtree
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // ---------- the four named cases ----------
    // LL: left child is left-heavy        -> one right rotation
    AVLNode* rotateLL(AVLNode* n) {
        log("LL (right rotation)", n);
        return rotateRight(n);
    }
    // RR: right child is right-heavy      -> one left rotation
    AVLNode* rotateRR(AVLNode* n) {
        log("RR (left rotation)", n);
        return rotateLeft(n);
    }
    // LR: left child is right-heavy       -> rotate left child left, then right
    AVLNode* rotateLR(AVLNode* n) {
        log("LR (left-right rotation)", n);
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    // RL: right child is left-heavy       -> rotate right child right, then left
    AVLNode* rotateRL(AVLNode* n) {
        log("RL (right-left rotation)", n);
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }

    // refresh height, check balance factor, rotate if it is outside -1..1
    AVLNode* rebalance(AVLNode* n) {
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {                                   // left side too tall
            if (balanceFactor(n->left) >= 0) return rotateLL(n);
            return rotateLR(n);
        }
        if (bf < -1) {                                  // right side too tall
            if (balanceFactor(n->right) <= 0) return rotateRR(n);
            return rotateRL(n);
        }
        return n;                                       // already balanced
    }

    // ---------- recursive insert / delete ----------
    AVLNode* insertNode(AVLNode* node, const MonsterType& m, bool& inserted) {
        if (node == NULL) {
            inserted = true;
            return new AVLNode(m);
        }
        if (m.id < node->data.id)      node->left = insertNode(node->left, m, inserted);
        else if (m.id > node->data.id) node->right = insertNode(node->right, m, inserted);
        else return node;                               // duplicate id: ignore
        return rebalance(node);                         // fix on the way back up
    }

    AVLNode* deleteNode(AVLNode* node, int id, bool& removed) {
        if (node == NULL) return NULL;

        if (id < node->data.id)      node->left = deleteNode(node->left, id, removed);
        else if (id > node->data.id) node->right = deleteNode(node->right, id, removed);
        else {
            removed = true;
            if (node->left == NULL || node->right == NULL) {
                // 0 or 1 child: replace the node by its child
                AVLNode* child = node->left ? node->left : node->right;
                delete node;
                return child;
            }
            // 2 children: copy the inorder successor (smallest in right subtree)
            // here, then delete that successor from the right subtree
            AVLNode* succ = node->right;
            while (succ->left != NULL) succ = succ->left;
            node->data = succ->data;
            bool dummy = false;
            node->right = deleteNode(node->right, succ->data.id, dummy);
        }
        return rebalance(node);
    }

    // ---------- recursive traversals ----------
    void visit(AVLNode* n, bool showName) {
        cout << n->data.id;
        if (showName) cout << " " << n->data.name;
        printed++;
        cout << ((printed % 6 == 0) ? "\n  " : "  ");
    }

    void inorderRec(AVLNode* n, bool showName) {            // left, node, right
        if (n == NULL) return;
        inorderRec(n->left, showName);
        visit(n, showName);
        inorderRec(n->right, showName);
    }
    void preorderRec(AVLNode* n, bool showName) {           // node, left, right
        if (n == NULL) return;
        visit(n, showName);
        preorderRec(n->left, showName);
        preorderRec(n->right, showName);
    }
    void postorderRec(AVLNode* n, bool showName) {          // left, right, node
        if (n == NULL) return;
        postorderRec(n->left, showName);
        postorderRec(n->right, showName);
        visit(n, showName);
    }

    // sideways picture: right subtree on top, root on the left
    void printRec(AVLNode* n, int depth) {
        if (n == NULL) return;
        printRec(n->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "        ";
        cout << n->data.id << " (h=" << n->height << ", bf=" << balanceFactor(n) << ")\n";
        printRec(n->left, depth + 1);
    }

    void destroy(AVLNode* n) {                              // postorder delete
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    AVLNode* findNode(int id) {
        AVLNode* cur = root;
        while (cur != NULL) {
            if (id == cur->data.id) return cur;
            cur = (id < cur->data.id) ? cur->left : cur->right;
        }
        return NULL;
    }

public:
    AVLTree() { root = NULL; count = 0; verbose = false; rotations = 0; printed = 0; }
    ~AVLTree() { destroy(root); }

    void setVerbose(bool v) { verbose = v; }
    int size() { return count; }
    bool isEmpty() { return root == NULL; }
    int getRotations() { return rotations; }

    // returns false if the id already exists
    bool insert(const MonsterType& m) {
        bool inserted = false;
        root = insertNode(root, m, inserted);
        if (inserted) count++;
        return inserted;
    }

    // returns false if the id was not in the tree
    bool remove(int id) {
        bool removed = false;
        root = deleteNode(root, id, removed);
        if (removed) count--;
        return removed;
    }

    // returns a pointer to the stored record or NULL. Used when the player
    // meets a monster: search(monsterId) -> weakness, attack, health...
    MonsterType* search(int id) {
        AVLNode* n = findNode(id);
        return n ? &n->data : NULL;
    }

    int getHeight() { return height(root); }

    // balance factor of the node with this id (0 if not found)
    int getBalanceFactor(int id) { return balanceFactor(findNode(id)); }

    void inorder(bool showName = true)   { printed = 0; cout << "  "; inorderRec(root, showName);   cout << "\n"; }
    void preorder(bool showName = false) { printed = 0; cout << "  "; preorderRec(root, showName); cout << "\n"; }
    void postorder(bool showName = false){ printed = 0; cout << "  "; postorderRec(root, showName);cout << "\n"; }

    void printTree() {
        if (root == NULL) { cout << "  (empty tree)\n"; return; }
        cout << "  (root on the left, right children on top)\n";
        printRec(root, 0);
    }

    // all monster types of the game (ids 101-110)
    void loadDefaults() {
        insert(MonsterType(101, "Cave Rat",     20,  4, ELEM_FIRE,      ELEM_NONE,      "A big, hungry rat."));
        insert(MonsterType(102, "Goblin",       30,  6, ELEM_ICE,       ELEM_NONE,      "Sneaky and quick."));
        insert(MonsterType(103, "Skeleton",     35,  7, ELEM_HOLY,      ELEM_POISON,    "Rattling bones of a dead guard."));
        insert(MonsterType(104, "Giant Spider", 40,  8, ELEM_FIRE,      ELEM_POISON,    "Its web covers the corridor."));
        insert(MonsterType(105, "Slime",        45,  5, ELEM_LIGHTNING, ELEM_ICE,       "A wobbling green blob."));
        insert(MonsterType(106, "Zombie",       50,  9, ELEM_HOLY,      ELEM_ICE,       "Slow, but it hits hard."));
        insert(MonsterType(107, "Wraith",       45, 11, ELEM_HOLY,      ELEM_LIGHTNING, "A ghost that drifts through walls."));
        insert(MonsterType(108, "Ice Golem",    70, 10, ELEM_FIRE,      ELEM_ICE,       "A walking wall of frozen stone."));
        insert(MonsterType(109, "Fire Imp",     55, 12, ELEM_ICE,       ELEM_FIRE,      "Throws sparks at anyone near."));
        insert(MonsterType(110, "Warden",      100, 15, ELEM_LIGHTNING, ELEM_HOLY,      "The labyrinth's guardian."));
    }
};
