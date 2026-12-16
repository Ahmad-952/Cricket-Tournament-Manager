#include "../include/Team.h"
#include "../include/LinkedList.h"
#include <iostream>
#include <cmath>
using namespace std;

// Default constructor
Team::Team() {
    teamID = 0;
    teamName = "";
    city = "";
    coachName = "";
    matchesPlayed = 0;
    wins = 0;
    losses = 0;
    ties = 0;
    points = 0;
    runsScored = 0;
    runsConceded = 0;
    oversFaced = 0.0;
    oversBowled = 0.0;
    netRunRate = 0.0;
    squadSize = 0;
    matchHistory = new LinkedList();
    
    // Initialize player IDs array
    for (int i = 0; i < 20; i++) {
        playerIDs[i] = -1;
    }
}

// Parameterized constructor
Team::Team(int id, string name, string c, string coach) {
    teamID = id;
    teamName = name;
    city = c;
    coachName = coach;
    matchesPlayed = 0;
    wins = 0;
    losses = 0;
    ties = 0;
    points = 0;
    runsScored = 0;
    runsConceded = 0;
    oversFaced = 0.0;
    oversBowled = 0.0;
    netRunRate = 0.0;
    squadSize = 0;
    matchHistory = new LinkedList();
    
    // Initialize player IDs array
    for (int i = 0; i < 20; i++) {
        playerIDs[i] = -1;
    }
}

// Destructor
Team::~Team() {
    delete matchHistory;
}

// Calculate Net Run Rate (NRR)
// NRR = (Total Runs Scored / Total Overs Faced) - (Total Runs Conceded / Total Overs Bowled)
void Team::calculateNRR() {
    if (oversFaced == 0 || oversBowled == 0) {
        netRunRate = 0.0;
        return;
    }
    
    float runRate = (float)runsScored / oversFaced;
    float concededRate = (float)runsConceded / oversBowled;
    netRunRate = runRate - concededRate;
}

// Add player to team squad
void Team::addPlayerToSquad(int playerID) {
    if (squadSize >= 20) {
        cout << "Squad is full. Cannot add more players." << endl;
        return;
    }
    
    // Check if player already in squad
    for (int i = 0; i < squadSize; i++) {
        if (playerIDs[i] == playerID) {
            cout << "Player already in squad." << endl;
            return;
        }
    }
    
    playerIDs[squadSize] = playerID;
    squadSize++;
    cout << "Player added to squad successfully." << endl;
}

// Display team information
void Team::display() const {
    cout << "\n========================================" << endl;
    cout << "Team ID: " << teamID << endl;
    cout << "Team Name: " << teamName << endl;
    cout << "City: " << city << endl;
    cout << "Coach: " << coachName << endl;
    cout << "========================================" << endl;
    cout << "Matches Played: " << matchesPlayed << endl;
    cout << "Wins: " << wins << endl;
    cout << "Losses: " << losses << endl;
    cout << "Ties: " << ties << endl;
    cout << "Points: " << points << endl;
    cout << "Runs Scored: " << runsScored << endl;
    cout << "Runs Conceded: " << runsConceded << endl;
    cout << "Overs Faced: " << oversFaced << endl;
    cout << "Overs Bowled: " << oversBowled << endl;
    cout << "Net Run Rate: " << netRunRate << endl;
    cout << "Squad Size: " << squadSize << endl;
    cout << "========================================" << endl;
}
