#include "../include/Player.h"
#include <iostream>
using namespace std;

// Default constructor
Player::Player() {
    playerID = 0;
    name = "";
    age = 0;
    teamID = -1;        // -1 means no team assigned
    role = "";
    totalRuns = 0;
    totalWickets = 0;
    matchesPlayed = 0;
}

// Parameterized constructor
Player::Player(int id, string n, int a, int tID, string r) {
    playerID = id;
    name = n;
    age = a;
    teamID = tID;
    role = r;
    totalRuns = 0;
    totalWickets = 0;
    matchesPlayed = 0;
}

// Display player information
void Player::display() const {
    cout << "Player ID: " << playerID << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Team ID: " << (teamID == -1 ? "No Team" : to_string(teamID)) << endl;
    cout << "Role: " << role << endl;
    cout << "Total Runs: " << totalRuns << endl;
    cout << "Total Wickets: " << totalWickets << endl;
    cout << "Matches Played: " << matchesPlayed << endl;
}
