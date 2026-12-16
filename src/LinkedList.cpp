#include "../include/LinkedList.h"
#include <iostream>
using namespace std;

// Match Node constructor
MatchNode::MatchNode(int id, string opp, string d, int rs, int rc, string res) {
    matchID = id;
    opponent = opp;
    date = d;
    runsScored = rs;
    runsConceded = rc;
    result = res;
    next = nullptr;
}

// LinkedList constructor
LinkedList::LinkedList() {
    head = nullptr;
}

// LinkedList destructor - free all nodes
LinkedList::~LinkedList() {
    MatchNode* current = head;
    while (current != nullptr) {
        MatchNode* temp = current;
        current = current->next;
        delete temp;
    }
}

// Insert match at the end of list
void LinkedList::insertMatch(int matchID, string opponent, string date, 
                             int runsScored, int runsConceded, string result) {
    // Create new node
    MatchNode* newNode = new MatchNode(matchID, opponent, date, runsScored, runsConceded, result);
    
    // If list is empty, make new node the head
    if (head == nullptr) {
        head = newNode;
        return;
    }
    
    // Otherwise, traverse to the end
    MatchNode* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    
    // Insert at end
    current->next = newNode;
}

// Display all matches in history
void LinkedList::display() const {
    if (head == nullptr) {
        cout << "No match history available." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "         MATCH HISTORY" << endl;
    cout << "========================================" << endl;
    
    MatchNode* current = head;
    int count = 1;
    
    while (current != nullptr) {
        cout << "\nMatch " << count << ":" << endl;
        cout << "  Match ID: " << current->matchID << endl;
        cout << "  Opponent: " << current->opponent << endl;
        cout << "  Date: " << current->date << endl;
        cout << "  Runs Scored: " << current->runsScored << endl;
        cout << "  Runs Conceded: " << current->runsConceded << endl;
        cout << "  Result: " << current->result << endl;
        cout << "----------------------------------------" << endl;
        
        current = current->next;
        count++;
    }
}

// Search for a match by ID
MatchNode* LinkedList::searchMatch(int matchID) {
    MatchNode* current = head;
    
    while (current != nullptr) {
        if (current->matchID == matchID) {
            return current;
        }
        current = current->next;
    }
    
    return nullptr;     // Not found
}

// Delete a match from history
void LinkedList::deleteMatch(int matchID) {
    if (head == nullptr) {
        cout << "Match history is empty." << endl;
        return;
    }
    
    // If head node needs to be deleted
    if (head->matchID == matchID) {
        MatchNode* temp = head;
        head = head->next;
        delete temp;
        cout << "Match deleted successfully." << endl;
        return;
    }
    
    // Search for the match
    MatchNode* current = head;
    while (current->next != nullptr && current->next->matchID != matchID) {
        current = current->next;
    }
    
    // If match found
    if (current->next != nullptr) {
        MatchNode* temp = current->next;
        current->next = current->next->next;
        delete temp;
        cout << "Match deleted successfully." << endl;
    } else {
        cout << "Match not found." << endl;
    }
}

// Check if list is empty
bool LinkedList::isEmpty() const {
    return head == nullptr;
}
