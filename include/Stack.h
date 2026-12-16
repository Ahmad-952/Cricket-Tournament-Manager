#ifndef STACK_H
#define STACK_H

// Match State - stores complete match state for undo
struct MatchState {
    int totalRuns;          // Total runs in current innings
    int totalWickets;       // Total wickets fallen
    int legalBalls;         // Number of legal deliveries
    float overs;            // Overs completed
    int extras;             // Extra runs (wides, no-balls, byes)
    
    // Current batsman stats
    int batsmanRuns;        // Runs scored by current batsman
    int batsmanBalls;       // Balls faced by current batsman
    
    // Current bowler stats
    int bowlerRuns;         // Runs conceded by current bowler
    int bowlerWickets;      // Wickets taken by current bowler
    int bowlerBalls;        // Balls bowled by current bowler
    
    MatchState();
    MatchState(int runs, int wickets, int balls, float ovs, int ext,
               int bRuns, int bBalls, int bwlRuns, int bwlWickets, int bwlBalls);
};

// Stack Node - node in the stack
class StackNode {
public:
    MatchState state;       // Match state data
    StackNode* next;        // Next node in stack
    
    StackNode(MatchState s);
};

// Stack class - implements undo functionality
class Stack {
private:
    StackNode* top;         // Top of the stack
    int size;               // Current number of elements
    
public:
    Stack();
    ~Stack();
    
    // Stack operations
    void push(MatchState state);
    MatchState pop();
    MatchState peek() const;
    bool isEmpty() const;
    int getSize() const;
    void clear();           // Clear entire stack
};

#endif
