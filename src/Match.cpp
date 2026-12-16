#include "../include/Match.h"
#include <iostream>
using namespace std;

// Default constructor
Match::Match() {
    matchID = 0;
    team1ID = 0;
    team2ID = 0;
    team1Name = "";
    team2Name = "";
    totalOvers = 20;
    currentInnings = 1;
    
    innings1Runs = 0;
    innings1Wickets = 0;
    innings1Overs = 0.0;
    innings1Extras = 0;
    innings1LegalBalls = 0;
    
    innings2Runs = 0;
    innings2Wickets = 0;
    innings2Overs = 0.0;
    innings2Extras = 0;
    innings2LegalBalls = 0;
    
    isCompleted = false;
    winnerTeamID = -1;
    resultSummary = "";
    
    undoStack = new Stack();
}

// Parameterized constructor
Match::Match(int id, int t1, int t2, string t1Name, string t2Name, int overs) {
    matchID = id;
    team1ID = t1;
    team2ID = t2;
    team1Name = t1Name;
    team2Name = t2Name;
    totalOvers = overs;
    currentInnings = 1;
    
    innings1Runs = 0;
    innings1Wickets = 0;
    innings1Overs = 0.0;
    innings1Extras = 0;
    innings1LegalBalls = 0;
    
    innings2Runs = 0;
    innings2Wickets = 0;
    innings2Overs = 0.0;
    innings2Extras = 0;
    innings2LegalBalls = 0;
    
    isCompleted = false;
    winnerTeamID = -1;
    resultSummary = "";
    
    undoStack = new Stack();
}

// Destructor
Match::~Match() {
    delete undoStack;
}

// Calculate overs from balls (6 balls = 1 over)
float Match::calculateOvers(int balls) const {
    int completeOvers = balls / 6;
    int remainingBalls = balls % 6;
    return completeOvers + (remainingBalls / 10.0);
}

// Check if current innings is complete
bool Match::isInningsComplete() const {
    if (currentInnings == 1) {
        // First innings ends when all overs bowled or 10 wickets fallen
        return (innings1LegalBalls >= totalOvers * 6) || (innings1Wickets >= 10);
    } else {
        // Second innings ends when target chased, all overs bowled, or 10 wickets fallen
        return (innings2Runs > innings1Runs) || 
               (innings2LegalBalls >= totalOvers * 6) || 
               (innings2Wickets >= 10);
    }
}

// Record a ball (main scoring function)
void Match::recordBall(int runs, bool isWicket, bool isWide, bool isNoBall, 
                      bool isBye, bool isLegBye) {
    if (isCompleted) {
        cout << "Match is already completed!" << endl;
        return;
    }
    
    // Save current state to undo stack before making changes
    MatchState currentState;
    if (currentInnings == 1) {
        currentState = MatchState(innings1Runs, innings1Wickets, innings1LegalBalls,
                                 innings1Overs, innings1Extras, 0, 0, 0, 0, 0);
    } else {
        currentState = MatchState(innings2Runs, innings2Wickets, innings2LegalBalls,
                                 innings2Overs, innings2Extras, 0, 0, 0, 0, 0);
    }
    undoStack->push(currentState);
    
    // Update score based on ball type
    if (currentInnings == 1) {
        // Wide or No-ball: add extra runs but don't count as legal ball
        if (isWide) {
            innings1Runs += runs + 1;   // Wide gives 1 run + any additional runs
            innings1Extras += runs + 1;
        } else if (isNoBall) {
            innings1Runs += runs + 1;   // No-ball gives 1 run + runs scored
            innings1Extras += 1;
            // No-ball is not a legal ball
        } else {
            // Legal delivery
            innings1Runs += runs;
            innings1LegalBalls++;
            innings1Overs = calculateOvers(innings1LegalBalls);
            
            if (isBye || isLegBye) {
                innings1Extras += runs;
            }
        }
        
        // Record wicket
        if (isWicket && !isNoBall) {    // Can't be out on no-ball
            innings1Wickets++;
        }
        
    } else {
        // Second innings
        if (isWide) {
            innings2Runs += runs + 1;
            innings2Extras += runs + 1;
        } else if (isNoBall) {
            innings2Runs += runs + 1;
            innings2Extras += 1;
        } else {
            innings2Runs += runs;
            innings2LegalBalls++;
            innings2Overs = calculateOvers(innings2LegalBalls);
            
            if (isBye || isLegBye) {
                innings2Extras += runs;
            }
        }
        
        if (isWicket && !isNoBall) {
            innings2Wickets++;
        }
    }
    
    // Check if innings completed
    if (isInningsComplete()) {
        if (currentInnings == 1) {
            cout << "\n*** First innings completed! ***" << endl;
            cout << "Target: " << (innings1Runs + 1) << " runs" << endl;
            switchInnings();
        } else {
            cout << "\n*** Match completed! ***" << endl;
            calculateResult();
        }
    }
}

// Undo the last ball
void Match::undoLastBall() {
    if (undoStack->isEmpty()) {
        cout << "No balls to undo!" << endl;
        return;
    }
    
    // Pop the previous state
    MatchState previousState = undoStack->pop();
    
    // Restore the state
    if (currentInnings == 1) {
        innings1Runs = previousState.totalRuns;
        innings1Wickets = previousState.totalWickets;
        innings1LegalBalls = previousState.legalBalls;
        innings1Overs = previousState.overs;
        innings1Extras = previousState.extras;
    } else {
        innings2Runs = previousState.totalRuns;
        innings2Wickets = previousState.totalWickets;
        innings2LegalBalls = previousState.legalBalls;
        innings2Overs = previousState.overs;
        innings2Extras = previousState.extras;
    }
    
    cout << "Last ball undone successfully!" << endl;
}

// Switch from first to second innings
void Match::switchInnings() {
    currentInnings = 2;
    undoStack->clear();     // Clear undo stack for new innings
}

// Calculate match result
void Match::calculateResult() {
    isCompleted = true;
    
    if (innings2Runs > innings1Runs) {
        winnerTeamID = team2ID;
        int wicketsRemaining = 10 - innings2Wickets;
        resultSummary = team2Name + " won by " + to_string(wicketsRemaining) + " wickets";
    } else if (innings2Runs < innings1Runs) {
        winnerTeamID = team1ID;
        int runMargin = innings1Runs - innings2Runs;
        resultSummary = team1Name + " won by " + to_string(runMargin) + " runs";
    } else {
        winnerTeamID = -1;      // Tie
        resultSummary = "Match Tied";
    }
}

// Display live scoreboard
void Match::displayScoreboard() const {
    cout << "\n========================================" << endl;
    cout << "         LIVE SCOREBOARD" << endl;
    cout << "========================================" << endl;
    cout << "Match ID: " << matchID << endl;
    cout << team1Name << " vs " << team2Name << endl;
    cout << "========================================" << endl;
    
    cout << "\nFirst Innings (" << team1Name << "):" << endl;
    cout << "Score: " << innings1Runs << "/" << innings1Wickets << endl;
    cout << "Overs: " << innings1Overs << " / " << totalOvers << endl;
    cout << "Extras: " << innings1Extras << endl;
    
    if (currentInnings == 2 || isCompleted) {
        cout << "\nSecond Innings (" << team2Name << "):" << endl;
        cout << "Score: " << innings2Runs << "/" << innings2Wickets << endl;
        cout << "Overs: " << innings2Overs << " / " << totalOvers << endl;
        cout << "Extras: " << innings2Extras << endl;
        cout << "Target: " << (innings1Runs + 1) << " runs" << endl;
        cout << "Required: " << (innings1Runs + 1 - innings2Runs) << " runs" << endl;
    }
    
    if (isCompleted) {
        cout << "\n*** MATCH RESULT ***" << endl;
        cout << resultSummary << endl;
    }
    
    cout << "========================================" << endl;
}
