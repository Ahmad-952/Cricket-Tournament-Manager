#ifndef TOURNAMENT_H
#define TOURNAMENT_H

#include "Team.h"
#include "Player.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "CircularQueue.h"
#include "MaxHeap.h"
#include "Match.h"

// Tournament class - main controller
class Tournament {
private:
    // Teams
    static const int MAX_TEAMS = 10;
    Team* teams[MAX_TEAMS];
    int teamCount;
    
    // Players (AVL Tree and Hash Table)
    AVLTree* playerTree;
    HashTable* playerHashTable;
    
    // Fixtures
    CircularQueue* fixtureQueue;
    
    // Leaderboards
    MaxHeap* runsHeap;
    MaxHeap* wicketsHeap;
    
    // Match counter
    int nextMatchID;
    int nextFixtureID;
    int nextPlayerID;
    
    // Helper functions
    void quickSort(Team** arr, int low, int high);
    int partition(Team** arr, int low, int high);
    Team* findTeamByID(int teamID);
    Team* findTeamByName(string name);
    
public:
    Tournament();
    ~Tournament();
    
    // Team management
    void addTeam(string name, string city, string coach);
    void displayAllTeams();
    void displayTeam(int teamID);
    void updateTeam(int teamID);
    bool deleteTeam(int teamID);
    Team* searchTeamByID(int teamID);
    
    // Player management
    void registerPlayer(string name, int age, string role);
    void displayAllPlayers();
    void displayPlayer(int playerID);
    void searchPlayerByID(int playerID);
    void searchPlayerByName(string name);
    void updatePlayer(int playerID);
    bool deletePlayer(int playerID);
    void assignPlayerToTeam(int playerID, int teamID);
    void displayTeamSquad(int teamID);
    
    // Fixtures
    void generateRoundRobinFixtures();
    void displayAllFixtures();
    void displayUpcomingFixtures();
    void displayCompletedMatches();
    
    // Live match
    void conductMatch();
    
    // Tournament standings
    void displayPointsTable();
    void displayTopRunScorers();
    void displayTopWicketTakers();
    
    // Data persistence
    void saveAllData();
    void loadAllData();
    
    // Getters
    int getTeamCount() const { return teamCount; }
    int getNextPlayerID() const { return nextPlayerID; }
};

#endif
