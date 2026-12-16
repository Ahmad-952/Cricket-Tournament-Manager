#ifndef AVLTREE_H
#define AVLTREE_H

#include "Player.h"

// AVL Tree Node - each node stores a player and balance information
class AVLNode {
public:
    Player* player;         // Pointer to player data
    AVLNode* left;          // Left child
    AVLNode* right;         // Right child
    int height;             // Height of this node
    
    AVLNode(Player* p);
};

// AVL Tree class - self-balancing BST for player management
class AVLTree {
private:
    AVLNode* root;          // Root of the tree
    
    // Helper functions (private - called internally)
    int getHeight(AVLNode* node);
    int getBalanceFactor(AVLNode* node);
    AVLNode* rightRotate(AVLNode* y);       // LL rotation
    AVLNode* leftRotate(AVLNode* x);        // RR rotation
    AVLNode* insertNode(AVLNode* node, Player* player);
    AVLNode* deleteNode(AVLNode* node, int playerID);
    AVLNode* findMin(AVLNode* node);
    AVLNode* searchNode(AVLNode* node, int playerID);
    void inorderTraversalHelper(AVLNode* node);
    void destroyTree(AVLNode* node);
    void collectAllPlayers(AVLNode* node, Player** players, int& index);
    
public:
    AVLTree();
    ~AVLTree();
    
    // Public interface functions
    void insert(Player* player);
    void remove(int playerID);
    Player* search(int playerID);
    void displayAll();              // Inorder traversal
    Player** getAllPlayers(int& count);  // Get all players as array
    int countNodes(AVLNode* node);
};

#endif
