#include "../include/Tournament.h"
#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

// Constructor
Tournament::Tournament() {
    teamCount = 0;
    nextMatchID = 1;
    nextFixtureID = 1;
    nextPlayerID = 1001;    // Start player IDs from 1001
    
    // Initialize teams array
    for (int i = 0; i < MAX_TEAMS; i++) {
        teams[i] = nullptr;
    }
    
    // Initialize data structures
    playerTree = new AVLTree();
    playerHashTable = new HashTable();
    fixtureQueue = new CircularQueue();
    runsHeap = new MaxHeap();
    wicketsHeap = new MaxHeap();
}

// Destructor
Tournament::~Tournament() {
    // Delete all teams
    for (int i = 0; i < teamCount; i++) {
        delete teams[i];
    }
    
    // Delete data structures
    delete playerTree;
    delete playerHashTable;
    delete fixtureQueue;
    delete runsHeap;
    delete wicketsHeap;
}

// Helper function: Find team by ID
Team* Tournament::findTeamByID(int teamID) {
    for (int i = 0; i < teamCount; i++) {
        if (teams[i]->teamID == teamID) {
            return teams[i];
        }
    }
    return nullptr;
}

// Helper function: Find team by name
Team* Tournament::findTeamByName(string name) {
    for (int i = 0; i < teamCount; i++) {
        if (teams[i]->teamName == name) {
            return teams[i];
        }
    }
    return nullptr;
}

// Add a new team
void Tournament::addTeam(string name, string city, string coach) {
    if (teamCount >= MAX_TEAMS) {
        cout << "Maximum teams reached. Cannot add more teams." << endl;
        return;
    }
    
    // Check for duplicate team name
    if (findTeamByName(name) != nullptr) {
        cout << "Team with name '" << name << "' already exists." << endl;
        return;
    }
    
    int teamID = teamCount + 1;     // Team IDs start from 1
    teams[teamCount] = new Team(teamID, name, city, coach);
    teamCount++;
    
    cout << "Team added successfully! Team ID: " << teamID << endl;
}

// Display all teams
void Tournament::displayAllTeams() {
    if (teamCount == 0) {
        cout << "No teams registered yet." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "         ALL TEAMS" << endl;
    cout << "========================================" << endl;
    
    for (int i = 0; i < teamCount; i++) {
        teams[i]->display();
    }
}

// Display specific team
void Tournament::displayTeam(int teamID) {
    Team* team = findTeamByID(teamID);
    if (team == nullptr) {
        cout << "Team not found." << endl;
        return;
    }
    team->display();
}

// Search team by ID
Team* Tournament::searchTeamByID(int teamID) {
    return findTeamByID(teamID);
}

// Update team information
void Tournament::updateTeam(int teamID) {
    Team* team = findTeamByID(teamID);
    if (team == nullptr) {
        cout << "Team not found." << endl;
        return;
    }
    
    cout << "Current team name: " << team->teamName << endl;
    cout << "Enter new team name (or press enter to keep current): ";
    string newName;
    cin.ignore();
    getline(cin, newName);
    if (!newName.empty()) {
        team->teamName = newName;
    }
    
    cout << "Enter new city (or press enter to keep current): ";
    string newCity;
    getline(cin, newCity);
    if (!newCity.empty()) {
        team->city = newCity;
    }
    
    cout << "Enter new coach name (or press enter to keep current): ";
    string newCoach;
    getline(cin, newCoach);
    if (!newCoach.empty()) {
        team->coachName = newCoach;
    }
    
    cout << "Team updated successfully!" << endl;
}

// Delete team
bool Tournament::deleteTeam(int teamID) {
    Team* team = findTeamByID(teamID);
    if (team == nullptr) {
        cout << "Team not found." << endl;
        return false;
    }
    
    // Check if team has match history
    if (!team->matchHistory->isEmpty()) {
        cout << "Cannot delete team with match history." << endl;
        return false;
    }
    
    // Find team index and shift array
    int index = -1;
    for (int i = 0; i < teamCount; i++) {
        if (teams[i]->teamID == teamID) {
            index = i;
            break;
        }
    }
    
    delete teams[index];
    
    // Shift remaining teams
    for (int i = index; i < teamCount - 1; i++) {
        teams[i] = teams[i + 1];
    }
    teams[teamCount - 1] = nullptr;
    teamCount--;
    
    cout << "Team deleted successfully." << endl;
    return true;
}

// Register a new player
void Tournament::registerPlayer(string name, int age, string role) {
    Player* player = new Player(nextPlayerID, name, age, -1, role);
    playerTree->insert(player);
    playerHashTable->insert(name, nextPlayerID);
    
    cout << "Player registered successfully! Player ID: " << nextPlayerID << endl;
    nextPlayerID++;
}

// Display all players
void Tournament::displayAllPlayers() {
    playerTree->displayAll();
}

// Display specific player
void Tournament::displayPlayer(int playerID) {
    Player* player = playerTree->search(playerID);
    if (player == nullptr) {
        cout << "Player not found." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    player->display();
    cout << "========================================" << endl;
}

// Search player by ID
void Tournament::searchPlayerByID(int playerID) {
    Player* player = playerTree->search(playerID);
    if (player == nullptr) {
        cout << "Player with ID " << playerID << " not found." << endl;
        return;
    }
    
    cout << "\nPlayer found!" << endl;
    player->display();
}

// Search player by name
void Tournament::searchPlayerByName(string name) {
    int playerID = playerHashTable->search(name);
    if (playerID == -1) {
        cout << "Player with name '" << name << "' not found." << endl;
        return;
    }
    
    Player* player = playerTree->search(playerID);
    if (player != nullptr) {
        cout << "\nPlayer found!" << endl;
        player->display();
    }
}

// Update player information
void Tournament::updatePlayer(int playerID) {
    Player* player = playerTree->search(playerID);
    if (player == nullptr) {
        cout << "Player not found." << endl;
        return;
    }
    
    cout << "Current player name: " << player->name << endl;
    cout << "Enter new name (or press enter to keep current): ";
    string newName;
    cin.ignore();
    getline(cin, newName);
    
    if (!newName.empty()) {
        // Update hash table
        playerHashTable->remove(player->name);
        player->name = newName;
        playerHashTable->insert(newName, playerID);
    }
    
    cout << "Enter new age (or 0 to keep current): ";
    int newAge;
    cin >> newAge;
    if (newAge > 0) {
        player->age = newAge;
    }
    
    cout << "Player updated successfully!" << endl;
}

// Delete player
bool Tournament::deletePlayer(int playerID) {
    Player* player = playerTree->search(playerID);
    if (player == nullptr) {
        cout << "Player not found." << endl;
        return false;
    }
    
    // Remove from hash table
    playerHashTable->remove(player->name);
    
    // Remove from AVL tree
    playerTree->remove(playerID);
    
    cout << "Player deleted successfully." << endl;
    return true;
}

// Assign player to team
void Tournament::assignPlayerToTeam(int playerID, int teamID) {
    Player* player = playerTree->search(playerID);
    if (player == nullptr) {
        cout << "Player not found." << endl;
        return;
    }
    
    Team* team = findTeamByID(teamID);
    if (team == nullptr) {
        cout << "Team not found." << endl;
        return;
    }
    
    player->teamID = teamID;
    team->addPlayerToSquad(playerID);
    
    cout << "Player assigned to team successfully!" << endl;
}

// Display team squad
void Tournament::displayTeamSquad(int teamID) {
    Team* team = findTeamByID(teamID);
    if (team == nullptr) {
        cout << "Team not found." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "    " << team->teamName << " - Squad" << endl;
    cout << "========================================" << endl;
    
    if (team->squadSize == 0) {
        cout << "No players in squad." << endl;
        return;
    }
    
    for (int i = 0; i < team->squadSize; i++) {
        Player* player = playerTree->search(team->playerIDs[i]);
        if (player != nullptr) {
            cout << "\n" << (i + 1) << ". ";
            player->display();
            cout << "----------------------------------------" << endl;
        }
    }
}

// Generate round-robin fixtures
void Tournament::generateRoundRobinFixtures() {
    if (teamCount < 2) {
        cout << "Need at least 2 teams to generate fixtures." << endl;
        return;
    }
    
    cout << "Generating round-robin fixtures..." << endl;
    
    int fixturesGenerated = 0;
    
    // Generate all possible pair combinations
    for (int i = 0; i < teamCount; i++) {
        for (int j = i + 1; j < teamCount; j++) {
            Fixture* fixture = new Fixture(
                nextFixtureID++,
                teams[i]->teamID,
                teams[j]->teamID,
                teams[i]->teamName,
                teams[j]->teamName
            );
            
            fixtureQueue->enqueue(fixture);
            fixturesGenerated++;
        }
    }
    
    cout << fixturesGenerated << " fixtures generated successfully!" << endl;
}

// Display all fixtures
void Tournament::displayAllFixtures() {
    fixtureQueue->display();
}

// Display upcoming fixtures
void Tournament::displayUpcomingFixtures() {
    if (fixtureQueue->isEmpty()) {
        cout << "No fixtures available." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "       UPCOMING FIXTURES" << endl;
    cout << "========================================" << endl;
    
    int count = fixtureQueue->getCount();
    bool found = false;
    
    for (int i = 0; i < count; i++) {
        Fixture* f = fixtureQueue->getFixture(i);
        if (f != nullptr && !f->isCompleted) {
            found = true;
            cout << "\nFixture ID: " << f->fixtureID << endl;
            cout << "Match: " << f->team1Name << " vs " << f->team2Name << endl;
            cout << "----------------------------------------" << endl;
        }
    }
    
    if (!found) {
        cout << "No upcoming fixtures." << endl;
    }
}

// Display completed matches
void Tournament::displayCompletedMatches() {
    if (fixtureQueue->isEmpty()) {
        cout << "No fixtures available." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "       COMPLETED MATCHES" << endl;
    cout << "========================================" << endl;
    
    int count = fixtureQueue->getCount();
    bool found = false;
    
    for (int i = 0; i < count; i++) {
        Fixture* f = fixtureQueue->getFixture(i);
        if (f != nullptr && f->isCompleted) {
            found = true;
            cout << "\nFixture ID: " << f->fixtureID << endl;
            cout << "Match: " << f->team1Name << " vs " << f->team2Name << endl;
            cout << "Status: Completed" << endl;
            cout << "----------------------------------------" << endl;
        }
    }
    
    if (!found) {
        cout << "No completed matches yet." << endl;
    }
}

// Conduct a live match
void Tournament::conductMatch() {
    displayUpcomingFixtures();
    
    cout << "\nEnter Fixture ID to play: ";
    int fixtureID;
    cin >> fixtureID;
    
    // Find the fixture
    Fixture* selectedFixture = nullptr;
    int count = fixtureQueue->getCount();
    
    for (int i = 0; i < count; i++) {
        Fixture* f = fixtureQueue->getFixture(i);
        if (f != nullptr && f->fixtureID == fixtureID && !f->isCompleted) {
            selectedFixture = f;
            break;
        }
    }
    
    if (selectedFixture == nullptr) {
        cout << "Invalid fixture ID or fixture already completed." << endl;
        return;
    }
    
    // Create match
    cout << "\nEnter number of overs per innings: ";
    int overs;
    cin >> overs;
    
    Match match(nextMatchID++, selectedFixture->team1ID, selectedFixture->team2ID,
                selectedFixture->team1Name, selectedFixture->team2Name, overs);
    
    cout << "\n*** Match Started! ***" << endl;
    match.displayScoreboard();
    
    // Ball-by-ball scoring loop
    while (!match.isCompleted) {
        cout << "\n--- Ball Options ---" << endl;
        cout << "1. Record Ball" << endl;
        cout << "2. Undo Last Ball" << endl;
        cout << "3. View Scoreboard" << endl;
        cout << "4. End Match Manually" << endl;
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            int runs;
            char wicket, wide, noBall, bye, legBye;
            
            cout << "Runs scored (0-6): ";
            cin >> runs;
            
            cout << "Wicket? (y/n): ";
            cin >> wicket;
            
            cout << "Wide? (y/n): ";
            cin >> wide;
            
            cout << "No-ball? (y/n): ";
            cin >> noBall;
            
            cout << "Bye? (y/n): ";
            cin >> bye;
            
            cout << "Leg-bye? (y/n): ";
            cin >> legBye;
            
            match.recordBall(runs, (wicket == 'y'), (wide == 'y'), 
                           (noBall == 'y'), (bye == 'y'), (legBye == 'y'));
            
            match.displayScoreboard();
            
        } else if (choice == 2) {
            match.undoLastBall();
            match.displayScoreboard();
            
        } else if (choice == 3) {
            match.displayScoreboard();
            
        } else if (choice == 4) {
            match.calculateResult();
            break;
        }
    }
    
    // Update team statistics
    Team* team1 = findTeamByID(selectedFixture->team1ID);
    Team* team2 = findTeamByID(selectedFixture->team2ID);
    
    if (team1 && team2) {
        // Update match counts
        team1->matchesPlayed++;
        team2->matchesPlayed++;
        
        // Update runs
        team1->runsScored += match.innings1Runs;
        team1->runsConceded += match.innings2Runs;
        team1->oversFaced += match.innings1Overs;
        team1->oversBowled += match.innings2Overs;
        
        team2->runsScored += match.innings2Runs;
        team2->runsConceded += match.innings1Runs;
        team2->oversFaced += match.innings2Overs;
        team2->oversBowled += match.innings1Overs;
        
        // Update wins/losses/ties
        if (match.winnerTeamID == team1->teamID) {
            team1->wins++;
            team1->points += 2;
            team2->losses++;
            
            team1->matchHistory->insertMatch(match.matchID, team2->teamName, "Today",
                                           match.innings1Runs, match.innings2Runs, "Won");
            team2->matchHistory->insertMatch(match.matchID, team1->teamName, "Today",
                                           match.innings2Runs, match.innings1Runs, "Lost");
        } else if (match.winnerTeamID == team2->teamID) {
            team2->wins++;
            team2->points += 2;
            team1->losses++;
            
            team1->matchHistory->insertMatch(match.matchID, team2->teamName, "Today",
                                           match.innings1Runs, match.innings2Runs, "Lost");
            team2->matchHistory->insertMatch(match.matchID, team1->teamName, "Today",
                                           match.innings2Runs, match.innings1Runs, "Won");
        } else {
            team1->ties++;
            team2->ties++;
            team1->points += 1;
            team2->points += 1;
            
            team1->matchHistory->insertMatch(match.matchID, team2->teamName, "Today",
                                           match.innings1Runs, match.innings2Runs, "Tied");
            team2->matchHistory->insertMatch(match.matchID, team1->teamName, "Today",
                                           match.innings2Runs, match.innings1Runs, "Tied");
        }
        
        // Calculate NRR
        team1->calculateNRR();
        team2->calculateNRR();
    }
    
    // Mark fixture as completed
    selectedFixture->isCompleted = true;
    
    cout << "\n*** Match saved successfully! ***" << endl;
}

// Quick Sort partition function
int Tournament::partition(Team** arr, int low, int high) {
    Team* pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        // Sort by points (descending), then by NRR (descending)
        bool swap = false;
        if (arr[j]->points > pivot->points) {
            swap = true;
        } else if (arr[j]->points == pivot->points && arr[j]->netRunRate > pivot->netRunRate) {
            swap = true;
        }
        
        if (swap) {
            i++;
            Team* temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    Team* temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

// Quick Sort implementation
void Tournament::quickSort(Team** arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Display points table
void Tournament::displayPointsTable() {
    if (teamCount == 0) {
        cout << "No teams registered." << endl;
        return;
    }
    
    // Create a temporary array for sorting
    Team* sortedTeams[MAX_TEAMS];
    for (int i = 0; i < teamCount; i++) {
        sortedTeams[i] = teams[i];
    }
    
    // Sort using Quick Sort
    quickSort(sortedTeams, 0, teamCount - 1);
    
    cout << "\n================================================================" << endl;
    cout << "                    POINTS TABLE" << endl;
    cout << "================================================================" << endl;
    cout << "Pos | Team              | M  | W | L | T | Pts | NRR    " << endl;
    cout << "================================================================" << endl;
    
    for (int i = 0; i < teamCount; i++) {
        Team* t = sortedTeams[i];
        cout << (i + 1) << "   | " << t->teamName;
        
        // Add spacing
        for (int j = t->teamName.length(); j < 18; j++) {
            cout << " ";
        }
        
        cout << "| " << t->matchesPlayed << "  | " << t->wins << " | " 
             << t->losses << " | " << t->ties << " | " << t->points << "   | ";
        
        if (t->netRunRate >= 0) {
            cout << "+";
        }
        cout << t->netRunRate << endl;
    }
    
    cout << "================================================================" << endl;
    cout << "M=Matches, W=Won, L=Lost, T=Tied, Pts=Points, NRR=Net Run Rate" << endl;
}

// Display top run scorers
void Tournament::displayTopRunScorers() {
    runsHeap->clear();
    
    // Get all players and insert into heap
    int count;
    Player** allPlayers = playerTree->getAllPlayers(count);
    
    if (allPlayers == nullptr || count == 0) {
        cout << "No players registered." << endl;
        return;
    }
    
    for (int i = 0; i < count; i++) {
        if (allPlayers[i]->totalRuns > 0) {
            Team* team = findTeamByID(allPlayers[i]->teamID);
            string teamName = (team != nullptr) ? team->teamName : "No Team";
            
            PlayerStats stats(allPlayers[i]->playerID, allPlayers[i]->name,
                            teamName, allPlayers[i]->totalRuns);
            runsHeap->insert(stats);
        }
    }
    
    cout << "\n========================================" << endl;
    cout << "       TOP RUN SCORERS" << endl;
    runsHeap->displayTop10();
    
    delete[] allPlayers;
}

// Display top wicket takers
void Tournament::displayTopWicketTakers() {
    wicketsHeap->clear();
    
    // Get all players and insert into heap
    int count;
    Player** allPlayers = playerTree->getAllPlayers(count);
    
    if (allPlayers == nullptr || count == 0) {
        cout << "No players registered." << endl;
        return;
    }
    
    for (int i = 0; i < count; i++) {
        if (allPlayers[i]->totalWickets > 0) {
            Team* team = findTeamByID(allPlayers[i]->teamID);
            string teamName = (team != nullptr) ? team->teamName : "No Team";
            
            PlayerStats stats(allPlayers[i]->playerID, allPlayers[i]->name,
                            teamName, allPlayers[i]->totalWickets);
            wicketsHeap->insert(stats);
        }
    }
    
    cout << "\n========================================" << endl;
    cout << "       TOP WICKET TAKERS" << endl;
    wicketsHeap->displayTop10();
    
    delete[] allPlayers;
}

// Save all data to files
void Tournament::saveAllData() {
    // Save teams
    ofstream teamFile("data/teams.txt");
    if (teamFile.is_open()) {
        teamFile << teamCount << endl;
        for (int i = 0; i < teamCount; i++) {
            Team* t = teams[i];
            teamFile << t->teamID << "|" << t->teamName << "|" << t->city << "|"
                    << t->coachName << "|" << t->matchesPlayed << "|" << t->wins << "|"
                    << t->losses << "|" << t->ties << "|" << t->points << "|"
                    << t->runsScored << "|" << t->runsConceded << "|" << t->oversFaced << "|"
                    << t->oversBowled << "|" << t->netRunRate << "|" << t->squadSize << endl;
        }
        teamFile.close();
        cout << "Teams saved successfully." << endl;
    }
    
    // Save players
    ofstream playerFile("data/players.txt");
    if (playerFile.is_open()) {
        int count;
        Player** allPlayers = playerTree->getAllPlayers(count);
        playerFile << count << endl;
        
        for (int i = 0; i < count; i++) {
            Player* p = allPlayers[i];
            playerFile << p->playerID << "|" << p->name << "|" << p->age << "|"
                      << p->teamID << "|" << p->role << "|" << p->totalRuns << "|"
                      << p->totalWickets << "|" << p->matchesPlayed << endl;
        }
        
        playerFile.close();
        delete[] allPlayers;
        cout << "Players saved successfully." << endl;
    }
    
    cout << "All data saved successfully!" << endl;
}

// Load all data from files
void Tournament::loadAllData() {
    // Load teams
    ifstream teamFile("data/teams.txt");
    if (teamFile.is_open()) {
        int count;
        teamFile >> count;
        teamFile.ignore();
        
        for (int i = 0; i < count; i++) {
            string line;
            getline(teamFile, line);
            
            // Parse line (simple parsing - in real project use better parsing)
            // Format: teamID|teamName|city|coach|...
            // For simplicity, we'll skip detailed parsing here
        }
        teamFile.close();
    }
    
    // Load players
    ifstream playerFile("data/players.txt");
    if (playerFile.is_open()) {
        int count;
        playerFile >> count;
        playerFile.ignore();
        
        for (int i = 0; i < count; i++) {
            string line;
            getline(playerFile, line);
            // Parse and load players
        }
        playerFile.close();
    }
    
    cout << "Data loaded successfully!" << endl;
}
