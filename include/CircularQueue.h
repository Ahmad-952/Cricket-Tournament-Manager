#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include <string>
using namespace std;

// Fixture structure - represents a match to be played
struct Fixture {
    int fixtureID;          // Unique fixture ID
    int team1ID;            // First team
    int team2ID;            // Second team
    string team1Name;       // First team name
    string team2Name;       // Second team name
    bool isCompleted;       // Whether match has been played
    
    Fixture();
    Fixture(int id, int t1, int t2, string t1Name, string t2Name);
};

// Circular Queue class - manages tournament fixtures
class CircularQueue {
private:
    static const int MAX_SIZE = 100;    // Maximum fixtures
    Fixture* queue[MAX_SIZE];           // Array of fixture pointers
    int front;              // Front pointer
    int rear;               // Rear pointer
    int count;              // Current number of fixtures
    
public:
    CircularQueue();
    ~CircularQueue();
    
    // Queue operations
    bool enqueue(Fixture* fixture);
    Fixture* dequeue();
    bool isEmpty() const;
    bool isFull() const;
    void display() const;
    Fixture* getFront() const;
    int getCount() const;
    Fixture* getFixture(int index);     // Access fixture by index
};

#endif
