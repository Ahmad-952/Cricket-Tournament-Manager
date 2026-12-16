#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
using namespace std;

// Hash table node for separate chaining (collision handling)
class HashNode {
public:
    string playerName;      // Key: player name
    int playerID;           // Value: player ID
    HashNode* next;         // Next node in chain (linked list)
    
    HashNode(string name, int id);
};

// Hash Table class - for quick player search by name
class HashTable {
private:
    static const int TABLE_SIZE = 100;  // Size of hash table
    HashNode* table[TABLE_SIZE];        // Array of linked lists
    
    // Hash function - converts string to index
    int hashFunction(string key);
    
public:
    HashTable();
    ~HashTable();
    
    // Public interface
    void insert(string playerName, int playerID);
    int search(string playerName);      // Returns playerID or -1 if not found
    void remove(string playerName);
    void display();                     // Show hash table contents
};

#endif
