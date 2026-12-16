#include "../include/AVLTree.h"
#include <iostream>
using namespace std;

// AVLNode constructor
AVLNode::AVLNode(Player* p) {
    player = p;
    left = nullptr;
    right = nullptr;
    height = 1;         // New node has height 1
}

// AVLTree constructor
AVLTree::AVLTree() {
    root = nullptr;
}

// AVLTree destructor - recursively delete all nodes
AVLTree::~AVLTree() {
    destroyTree(root);
}

// Helper function to destroy tree
void AVLTree::destroyTree(AVLNode* node) {
    if (node == nullptr) return;
    
    destroyTree(node->left);
    destroyTree(node->right);
    delete node->player;    // Delete player data
    delete node;            // Delete node itself
}

// Get height of a node
int AVLTree::getHeight(AVLNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

// Calculate balance factor of a node
// Balance Factor = Height(Left Subtree) - Height(Right Subtree)
int AVLTree::getBalanceFactor(AVLNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

// RIGHT ROTATION (LL Case)
// Used when left subtree is too heavy
//       y                           x
//      / \      Right Rotate       / \
//     x   T3    ----------->      T1  y
//    / \                             / \
//   T1  T2                          T2  T3
AVLNode* AVLTree::rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    
    // Perform rotation
    x->right = y;
    y->left = T2;
    
    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    
    return x;   // New root
}

// LEFT ROTATION (RR Case)
// Used when right subtree is too heavy
//     x                               y
//    / \        Left Rotate          / \
//   T1  y       ----------->        x   T3
//      / \                         / \
//     T2  T3                      T1  T2
AVLNode* AVLTree::leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    
    // Perform rotation
    y->left = x;
    x->right = T2;
    
    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    
    return y;   // New root
}

// Insert a player into AVL tree
AVLNode* AVLTree::insertNode(AVLNode* node, Player* player) {
    // 1. Perform normal BST insertion
    if (node == nullptr) {
        return new AVLNode(player);
    }
    
    if (player->playerID < node->player->playerID) {
        node->left = insertNode(node->left, player);
    } else if (player->playerID > node->player->playerID) {
        node->right = insertNode(node->right, player);
    } else {
        // Duplicate IDs not allowed
        cout << "Player with ID " << player->playerID << " already exists." << endl;
        return node;
    }
    
    // 2. Update height of current node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    
    // 3. Get balance factor to check if node became unbalanced
    int balance = getBalanceFactor(node);
    
    // 4. If unbalanced, there are 4 cases:
    
    // Left-Left Case (LL)
    if (balance > 1 && player->playerID < node->left->player->playerID) {
        return rightRotate(node);
    }
    
    // Right-Right Case (RR)
    if (balance < -1 && player->playerID > node->right->player->playerID) {
        return leftRotate(node);
    }
    
    // Left-Right Case (LR)
    if (balance > 1 && player->playerID > node->left->player->playerID) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // Right-Left Case (RL)
    if (balance < -1 && player->playerID < node->right->player->playerID) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;    // Return unchanged node
}

// Public insert function
void AVLTree::insert(Player* player) {
    root = insertNode(root, player);
}

// Find minimum value node (leftmost node)
AVLNode* AVLTree::findMin(AVLNode* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Delete a player from AVL tree
AVLNode* AVLTree::deleteNode(AVLNode* node, int playerID) {
    // 1. Perform standard BST delete
    if (node == nullptr) {
        return node;
    }
    
    if (playerID < node->player->playerID) {
        node->left = deleteNode(node->left, playerID);
    } else if (playerID > node->player->playerID) {
        node->right = deleteNode(node->right, playerID);
    } else {
        // Node to be deleted found
        
        // Node with only one child or no child
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* temp = node->left ? node->left : node->right;
            
            // No child case
            if (temp == nullptr) {
                temp = node;
                node = nullptr;
            } else {
                // One child case - copy contents
                *node = *temp;
            }
            
            delete temp;
        } else {
            // Node with two children
            // Get inorder successor (smallest in right subtree)
            AVLNode* temp = findMin(node->right);
            
            // Copy successor's data to this node
            node->player = temp->player;
            
            // Delete the successor
            node->right = deleteNode(node->right, temp->player->playerID);
        }
    }
    
    // If tree had only one node
    if (node == nullptr) {
        return node;
    }
    
    // 2. Update height
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    
    // 3. Get balance factor
    int balance = getBalanceFactor(node);
    
    // 4. Balance the tree (4 cases)
    
    // Left-Left Case
    if (balance > 1 && getBalanceFactor(node->left) >= 0) {
        return rightRotate(node);
    }
    
    // Left-Right Case
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // Right-Right Case
    if (balance < -1 && getBalanceFactor(node->right) <= 0) {
        return leftRotate(node);
    }
    
    // Right-Left Case
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;
}

// Public delete function
void AVLTree::remove(int playerID) {
    root = deleteNode(root, playerID);
}

// Search for a player by ID
AVLNode* AVLTree::searchNode(AVLNode* node, int playerID) {
    if (node == nullptr || node->player->playerID == playerID) {
        return node;
    }
    
    if (playerID < node->player->playerID) {
        return searchNode(node->left, playerID);
    }
    
    return searchNode(node->right, playerID);
}

// Public search function
Player* AVLTree::search(int playerID) {
    AVLNode* result = searchNode(root, playerID);
    if (result == nullptr) {
        return nullptr;
    }
    return result->player;
}

// Inorder traversal helper (displays in sorted order)
void AVLTree::inorderTraversalHelper(AVLNode* node) {
    if (node == nullptr) {
        return;
    }
    
    inorderTraversalHelper(node->left);
    
    cout << "\n----------------------------------------" << endl;
    node->player->display();
    
    inorderTraversalHelper(node->right);
}

// Public display function
void AVLTree::displayAll() {
    if (root == nullptr) {
        cout << "No players in database." << endl;
        return;
    }
    
    cout << "\n=======================================" << endl;
    cout << "       ALL PLAYERS (Sorted by ID)" << endl;
    cout << "=======================================" << endl;
    
    inorderTraversalHelper(root);
}

// Count total nodes in tree
int AVLTree::countNodes(AVLNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + countNodes(node->left) + countNodes(node->right);
}

// Collect all players into an array
void AVLTree::collectAllPlayers(AVLNode* node, Player** players, int& index) {
    if (node == nullptr) {
        return;
    }
    
    collectAllPlayers(node->left, players, index);
    players[index++] = node->player;
    collectAllPlayers(node->right, players, index);
}

// Get all players as an array
Player** AVLTree::getAllPlayers(int& count) {
    count = countNodes(root);
    if (count == 0) {
        return nullptr;
    }
    
    Player** players = new Player*[count];
    int index = 0;
    collectAllPlayers(root, players, index);
    
    return players;
}
