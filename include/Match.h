#ifndef MATCH_H
#define MATCH_H

#include <string>
#include "Stack.h"
using namespace std;

// Match class - handles live scoring
class Match {
public:
    int matchID;
    int team1ID;
    int team2ID;
    string team1Name;
    string team2Name;
    
    // Match configuration
    int totalOvers;         // Overs per innings (e.g., 20)
    int currentInnings;     // 1 or 2
    
    // First innings
    int innings1Runs;
    int innings1Wickets;
    float innings1Overs;
    int innings1Extras;
    int innings1LegalBalls;
    
    // Second innings
    int innings2Runs;
    int innings2Wickets;
    float innings2Overs;
    int innings2Extras;
    int innings2LegalBalls;
    
    // Match result
    bool isCompleted;
    int winnerTeamID;
    string resultSummary;
    
    // Undo stack
    Stack* undoStack;
    
    // Constructor
    Match();
    Match(int id, int t1, int t2, string t1Name, string t2Name, int overs);
    ~Match();
    
    // Match operations
    void recordBall(int runs, bool isWicket, bool isWide, bool isNoBall, 
                   bool isBye, bool isLegBye);
    void undoLastBall();
    void displayScoreboard() const;
    void switchInnings();
    void calculateResult();
    
    // Helper functions
    float calculateOvers(int balls) const;
    bool isInningsComplete() const;
};

#endif
