#include "../include/CircularQueue.h"
#include <iostream>
using namespace std;

// Fixture constructors
Fixture::Fixture() {
    fixtureID = 0;
    team1ID = 0;
    team2ID = 0;
    team1Name = "";
    team2Name = "";
    isCompleted = false;
}

Fixture::Fixture(int id, int t1, int t2, string t1Name, string t2Name) {
    fixtureID = id;
    team1ID = t1;
    team2ID = t2;
    team1Name = t1Name;
    team2Name = t2Name;
    isCompleted = false;
}

// CircularQueue constructor
CircularQueue::CircularQueue() {
    front = 0;
    rear = -1;
    count = 0;
    
    // Initialize all pointers to null
    for (int i = 0; i < MAX_SIZE; i++) {
        queue[i] = nullptr;
    }
}

// CircularQueue destructor - free all fixtures
CircularQueue::~CircularQueue() {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (queue[i] != nullptr) {
            delete queue[i];
        }
    }
}

// Add fixture to queue
bool CircularQueue::enqueue(Fixture* fixture) {
    if (isFull()) {
        cout << "Queue is full. Cannot add more fixtures." << endl;
        return false;
    }
    
    // Calculate next rear position using modulo (circular)
    rear = (rear + 1) % MAX_SIZE;
    queue[rear] = fixture;
    count++;
    return true;
}

// Remove fixture from queue
Fixture* CircularQueue::dequeue() {
    if (isEmpty()) {
        cout << "Queue is empty." << endl;
        return nullptr;
    }
    
    Fixture* fixture = queue[front];
    queue[front] = nullptr;
    front = (front + 1) % MAX_SIZE;     // Move front circularly
    count--;
    return fixture;
}

// Check if queue is empty
bool CircularQueue::isEmpty() const {
    return count == 0;
}

// Check if queue is full
bool CircularQueue::isFull() const {
    return count == MAX_SIZE;
}

// Display all fixtures in queue
void CircularQueue::display() const {
    if (isEmpty()) {
        cout << "No fixtures available." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "       TOURNAMENT FIXTURES" << endl;
    cout << "========================================" << endl;
    
    int index = front;
    for (int i = 0; i < count; i++) {
        Fixture* f = queue[index];
        if (f != nullptr) {
            cout << "\nFixture " << (i + 1) << ":" << endl;
            cout << "  Fixture ID: " << f->fixtureID << endl;
            cout << "  Match: " << f->team1Name << " vs " << f->team2Name << endl;
            cout << "  Status: " << (f->isCompleted ? "Completed" : "Upcoming") << endl;
            cout << "----------------------------------------" << endl;
        }
        index = (index + 1) % MAX_SIZE;
    }
}

// Get front fixture without removing
Fixture* CircularQueue::getFront() const {
    if (isEmpty()) {
        return nullptr;
    }
    return queue[front];
}

// Get current count
int CircularQueue::getCount() const {
    return count;
}

// Get fixture by index (0 to count-1)
Fixture* CircularQueue::getFixture(int index) {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    
    int actualIndex = (front + index) % MAX_SIZE;
    return queue[actualIndex];
}
