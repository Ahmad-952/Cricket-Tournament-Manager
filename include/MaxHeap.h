#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <string>
using namespace std;

// Player Stats - structure for heap elements
struct PlayerStats {
    int playerID;
    string playerName;
    string teamName;
    int value;              // Runs or wickets depending on heap type
    
    PlayerStats();
    PlayerStats(int id, string name, string team, int val);
};

// Max Heap class - for maintaining top players
class MaxHeap {
private:
    static const int MAX_SIZE = 1000;   // Maximum heap size
    PlayerStats heap[MAX_SIZE];         // Array to store heap
    int size;                           // Current number of elements
    
    // Helper functions
    int parent(int i);
    int leftChild(int i);
    int rightChild(int i);
    void heapifyUp(int index);
    void heapifyDown(int index);
    void swap(PlayerStats& a, PlayerStats& b);
    
public:
    MaxHeap();
    
    // Heap operations
    void insert(PlayerStats stats);
    PlayerStats extractMax();
    PlayerStats getMax() const;
    bool isEmpty() const;
    int getSize() const;
    void display() const;
    void displayTop10() const;      // Display top 10 players
    void clear();
};

#endif
