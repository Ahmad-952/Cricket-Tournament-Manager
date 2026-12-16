#include "../include/MaxHeap.h"
#include <iostream>
using namespace std;

// PlayerStats constructors
PlayerStats::PlayerStats() {
    playerID = 0;
    playerName = "";
    teamName = "";
    value = 0;
}

PlayerStats::PlayerStats(int id, string name, string team, int val) {
    playerID = id;
    playerName = name;
    teamName = team;
    value = val;
}

// MaxHeap constructor
MaxHeap::MaxHeap() {
    size = 0;
}

// Get parent index
int MaxHeap::parent(int i) {
    return (i - 1) / 2;
}

// Get left child index
int MaxHeap::leftChild(int i) {
    return 2 * i + 1;
}

// Get right child index
int MaxHeap::rightChild(int i) {
    return 2 * i + 2;
}

// Swap two player stats
void MaxHeap::swap(PlayerStats& a, PlayerStats& b) {
    PlayerStats temp = a;
    a = b;
    b = temp;
}

// Heapify up - move element up until heap property satisfied
// Used after insertion
void MaxHeap::heapifyUp(int index) {
    // If we're at root, stop
    if (index == 0) {
        return;
    }
    
    int parentIndex = parent(index);
    
    // If current element is greater than parent, swap and continue
    if (heap[index].value > heap[parentIndex].value) {
        swap(heap[index], heap[parentIndex]);
        heapifyUp(parentIndex);
    }
}

// Heapify down - move element down until heap property satisfied
// Used after extraction
void MaxHeap::heapifyDown(int index) {
    int largest = index;
    int left = leftChild(index);
    int right = rightChild(index);
    
    // Find largest among node, left child, and right child
    if (left < size && heap[left].value > heap[largest].value) {
        largest = left;
    }
    
    if (right < size && heap[right].value > heap[largest].value) {
        largest = right;
    }
    
    // If largest is not current node, swap and continue
    if (largest != index) {
        swap(heap[index], heap[largest]);
        heapifyDown(largest);
    }
}

// Insert a player stat into heap
void MaxHeap::insert(PlayerStats stats) {
    if (size >= MAX_SIZE) {
        cout << "Heap is full. Cannot insert." << endl;
        return;
    }
    
    // Insert at the end
    heap[size] = stats;
    size++;
    
    // Fix the heap property by moving up
    heapifyUp(size - 1);
}

// Extract maximum element
PlayerStats MaxHeap::extractMax() {
    if (isEmpty()) {
        cout << "Heap is empty!" << endl;
        return PlayerStats();
    }
    
    // Store max value
    PlayerStats maxStats = heap[0];
    
    // Move last element to root
    heap[0] = heap[size - 1];
    size--;
    
    // Fix heap property by moving down
    if (size > 0) {
        heapifyDown(0);
    }
    
    return maxStats;
}

// Get maximum without removing
PlayerStats MaxHeap::getMax() const {
    if (isEmpty()) {
        cout << "Heap is empty!" << endl;
        return PlayerStats();
    }
    return heap[0];
}

// Check if heap is empty
bool MaxHeap::isEmpty() const {
    return size == 0;
}

// Get current size
int MaxHeap::getSize() const {
    return size;
}

// Display all elements in heap
void MaxHeap::display() const {
    if (isEmpty()) {
        cout << "Heap is empty." << endl;
        return;
    }
    
    cout << "\nHeap contents:" << endl;
    for (int i = 0; i < size; i++) {
        cout << heap[i].playerName << " (" << heap[i].teamName << "): " 
             << heap[i].value << endl;
    }
}

// Display top 10 players
void MaxHeap::displayTop10() const {
    if (isEmpty()) {
        cout << "No data available." << endl;
        return;
    }
    
    // Create a temporary copy of the heap
    MaxHeap tempHeap;
    for (int i = 0; i < size; i++) {
        tempHeap.insert(heap[i]);
    }
    
    // Extract top 10 (or less if heap size < 10)
    int count = (size < 10) ? size : 10;
    
    cout << "\n========================================" << endl;
    cout << "Rank | Player Name         | Team         | Value" << endl;
    cout << "========================================" << endl;
    
    for (int i = 0; i < count; i++) {
        PlayerStats stats = tempHeap.extractMax();
        cout << (i + 1) << "    | " << stats.playerName;
        
        // Add spacing for alignment
        for (int j = stats.playerName.length(); j < 20; j++) {
            cout << " ";
        }
        
        cout << "| " << stats.teamName;
        for (int j = stats.teamName.length(); j < 13; j++) {
            cout << " ";
        }
        
        cout << "| " << stats.value << endl;
    }
    cout << "========================================" << endl;
}

// Clear the heap
void MaxHeap::clear() {
    size = 0;
}
