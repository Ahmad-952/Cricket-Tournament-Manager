#include "../include/HashTable.h"
#include <iostream>
using namespace std;

// HashNode constructor
HashNode::HashNode(string name, int id) {
    playerName = name;
    playerID = id;
    next = nullptr;
}

// HashTable constructor - initialize all buckets to null
HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

// HashTable destructor - free all nodes
HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

// Hash function - converts string to table index
// Simple hash: sum ASCII values of characters, then modulo table size
int HashTable::hashFunction(string key) {
    int hash = 0;
    for (int i = 0; i < key.length(); i++) {
        hash += (int)key[i];    // Add ASCII value of each character
    }
    return hash % TABLE_SIZE;    // Return index in range [0, TABLE_SIZE-1]
}

// Insert a player name and ID into hash table
void HashTable::insert(string playerName, int playerID) {
    int index = hashFunction(playerName);
    
    // Check if name already exists
    HashNode* current = table[index];
    while (current != nullptr) {
        if (current->playerName == playerName) {
            current->playerID = playerID;   // Update existing entry
            return;
        }
        current = current->next;
    }
    
    // Create new node and insert at beginning of chain
    HashNode* newNode = new HashNode(playerName, playerID);
    newNode->next = table[index];
    table[index] = newNode;
}

// Search for a player by name
// Returns playerID if found, -1 otherwise
int HashTable::search(string playerName) {
    int index = hashFunction(playerName);
    
    // Traverse the chain at this index
    HashNode* current = table[index];
    while (current != nullptr) {
        if (current->playerName == playerName) {
            return current->playerID;   // Found!
        }
        current = current->next;
    }
    
    return -1;  // Not found
}

// Remove a player from hash table
void HashTable::remove(string playerName) {
    int index = hashFunction(playerName);
    
    HashNode* current = table[index];
    HashNode* prev = nullptr;
    
    // Search for the node
    while (current != nullptr && current->playerName != playerName) {
        prev = current;
        current = current->next;
    }
    
    // If not found
    if (current == nullptr) {
        cout << "Player not found in hash table." << endl;
        return;
    }
    
    // If node is first in chain
    if (prev == nullptr) {
        table[index] = current->next;
    } else {
        prev->next = current->next;
    }
    
    delete current;
}

// Display hash table contents (for demonstration)
void HashTable::display() {
    cout << "\n========================================" << endl;
    cout << "       HASH TABLE CONTENTS" << endl;
    cout << "========================================" << endl;
    
    bool isEmpty = true;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != nullptr) {
            isEmpty = false;
            cout << "Index " << i << ": ";
            
            HashNode* current = table[i];
            while (current != nullptr) {
                cout << "[" << current->playerName << ":" << current->playerID << "] ";
                if (current->next != nullptr) {
                    cout << "-> ";
                }
                current = current->next;
            }
            cout << endl;
        }
    }
    
    if (isEmpty) {
        cout << "Hash table is empty." << endl;
    }
    cout << "========================================" << endl;
}
