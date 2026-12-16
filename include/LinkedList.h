#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <string>
using namespace std;

// Match record node for linked list
class MatchNode {
public:
    int matchID;            // Unique match identifier
    string opponent;        // Opponent team name
    string date;            // Match date
    int runsScored;         // Runs scored by this team
    int runsConceded;       // Runs conceded to opponent
    string result;          // "Won", "Lost", or "Tied"
    MatchNode* next;        // Pointer to next match
    
    MatchNode(int id, string opp, string d, int rs, int rc, string res);
};

// Singly Linked List class - stores match history for each team
class LinkedList {
private:
    MatchNode* head;        // First node in the list
    
public:
    LinkedList();
    ~LinkedList();
    
    // Public interface
    void insertMatch(int matchID, string opponent, string date, 
                    int runsScored, int runsConceded, string result);
    void display() const;
    MatchNode* searchMatch(int matchID);
    void deleteMatch(int matchID);
    bool isEmpty() const;
};

#endif
