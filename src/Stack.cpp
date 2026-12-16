#include "../include/Stack.h"
#include <iostream>
using namespace std;

// MatchState constructors
MatchState::MatchState() {
    totalRuns = 0;
    totalWickets = 0;
    legalBalls = 0;
    overs = 0.0;
    extras = 0;
    batsmanRuns = 0;
    batsmanBalls = 0;
    bowlerRuns = 0;
    bowlerWickets = 0;
    bowlerBalls = 0;
}

MatchState::MatchState(int runs, int wickets, int balls, float ovs, int ext,
                       int bRuns, int bBalls, int bwlRuns, int bwlWickets, int bwlBalls) {
    totalRuns = runs;
    totalWickets = wickets;
    legalBalls = balls;
    overs = ovs;
    extras = ext;
    batsmanRuns = bRuns;
    batsmanBalls = bBalls;
    bowlerRuns = bwlRuns;
    bowlerWickets = bwlWickets;
    bowlerBalls = bwlBalls;
}

// StackNode constructor
StackNode::StackNode(MatchState s) {
    state = s;
    next = nullptr;
}

// Stack constructor
Stack::Stack() {
    top = nullptr;
    size = 0;
}

// Stack destructor - free all nodes
Stack::~Stack() {
    clear();
}

// Push a state onto the stack
void Stack::push(MatchState state) {
    StackNode* newNode = new StackNode(state);
    newNode->next = top;
    top = newNode;
    size++;
}

// Pop a state from the stack
MatchState Stack::pop() {
    if (isEmpty()) {
        cout << "Stack is empty! Cannot undo." << endl;
        return MatchState();    // Return empty state
    }
    
    StackNode* temp = top;
    MatchState state = top->state;
    top = top->next;
    delete temp;
    size--;
    
    return state;
}

// Peek at top state without removing
MatchState Stack::peek() const {
    if (isEmpty()) {
        cout << "Stack is empty!" << endl;
        return MatchState();
    }
    
    return top->state;
}

// Check if stack is empty
bool Stack::isEmpty() const {
    return top == nullptr;
}

// Get current size of stack
int Stack::getSize() const {
    return size;
}

// Clear entire stack
void Stack::clear() {
    while (!isEmpty()) {
        pop();
    }
}
