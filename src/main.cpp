#include <iostream>
#include <cstdlib>
#include "../include/Tournament.h"
using namespace std;

// Function prototypes
void displayMainMenu();
void teamManagementMenu(Tournament& tournament);
void playerManagementMenu(Tournament& tournament);
void fixtureMenu(Tournament& tournament);
void searchAndReports(Tournament& tournament);
void clearScreen();
void pauseScreen();

int main() {
    Tournament tournament;
    
    cout << "========================================" << endl;
    cout << "   CRICKET TOURNAMENT MANAGER" << endl;
    cout << "       (PSL Style)" << endl;
    cout << "========================================" << endl;
    cout << "\nWelcome to the Cricket Tournament Manager!" << endl;
    cout << "Loading data..." << endl;
    
    // Uncomment to load data from files
    // tournament.loadAllData();
    
    pauseScreen();
    
    int choice;
    bool running = true;
    
    while (running) {
        clearScreen();
        displayMainMenu();
        
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                teamManagementMenu(tournament);
                break;
                
            case 2:
                playerManagementMenu(tournament);
                break;
                
            case 3:
                fixtureMenu(tournament);
                break;
                
            case 4:
                clearScreen();
                tournament.conductMatch();
                pauseScreen();
                break;
                
            case 5:
                clearScreen();
                tournament.displayPointsTable();
                pauseScreen();
                break;
                
            case 6:
                clearScreen();
                tournament.displayTopRunScorers();
                pauseScreen();
                break;
                
            case 7:
                clearScreen();
                tournament.displayTopWicketTakers();
                pauseScreen();
                break;
                
            case 8:
                searchAndReports(tournament);
                break;
                
            case 9:
                clearScreen();
                cout << "Saving all data..." << endl;
                tournament.saveAllData();
                pauseScreen();
                break;
                
            case 0:
                clearScreen();
                cout << "\n========================================" << endl;
                cout << "Thank you for using Cricket Tournament Manager!" << endl;
                cout << "========================================" << endl;
                running = false;
                break;
                
            default:
                cout << "Invalid choice. Please try again." << endl;
                pauseScreen();
        }
    }
    
    return 0;
}

// Display main menu
void displayMainMenu() {
    cout << "\n========================================" << endl;
    cout << "       CRICKET TOURNAMENT MANAGER" << endl;
    cout << "========================================" << endl;
    cout << "\n1. Team Management" << endl;
    cout << "2. Player Management" << endl;
    cout << "3. Tournament Fixtures" << endl;
    cout << "4. Live Match Scoring" << endl;
    cout << "5. Points Table" << endl;
    cout << "6. Top Run Scorers" << endl;
    cout << "7. Top Wicket Takers" << endl;
    cout << "8. Search and Reports" << endl;
    cout << "9. Save Data" << endl;
    cout << "0. Exit" << endl;
    cout << "\n========================================" << endl;
}

// Team Management submenu
void teamManagementMenu(Tournament& tournament) {
    int choice;
    bool back = false;
    
    while (!back) {
        clearScreen();
        cout << "\n========================================" << endl;
        cout << "       TEAM MANAGEMENT" << endl;
        cout << "========================================" << endl;
        cout << "1. Add Team" << endl;
        cout << "2. View All Teams" << endl;
        cout << "3. View Team Details" << endl;
        cout << "4. Update Team" << endl;
        cout << "5. Delete Team" << endl;
        cout << "6. View Team Squad" << endl;
        cout << "7. View Team Match History" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                clearScreen();
                string name, city, coach;
                cout << "Enter team name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter city: ";
                getline(cin, city);
                cout << "Enter coach name: ";
                getline(cin, coach);
                tournament.addTeam(name, city, coach);
                pauseScreen();
                break;
            }
            
            case 2:
                clearScreen();
                tournament.displayAllTeams();
                pauseScreen();
                break;
                
            case 3: {
                clearScreen();
                int teamID;
                cout << "Enter Team ID: ";
                cin >> teamID;
                tournament.displayTeam(teamID);
                pauseScreen();
                break;
            }
            
            case 4: {
                clearScreen();
                int teamID;
                cout << "Enter Team ID to update: ";
                cin >> teamID;
                tournament.updateTeam(teamID);
                pauseScreen();
                break;
            }
            
            case 5: {
                clearScreen();
                int teamID;
                cout << "Enter Team ID to delete: ";
                cin >> teamID;
                tournament.deleteTeam(teamID);
                pauseScreen();
                break;
            }
            
            case 6: {
                clearScreen();
                int teamID;
                cout << "Enter Team ID: ";
                cin >> teamID;
                tournament.displayTeamSquad(teamID);
                pauseScreen();
                break;
            }
            
            case 7: {
                clearScreen();
                int teamID;
                cout << "Enter Team ID: ";
                cin >> teamID;
                Team* team = tournament.searchTeamByID(teamID);
                if (team != nullptr) {
                    team->matchHistory->display();
                } else {
                    cout << "Team not found." << endl;
                }
                pauseScreen();
                break;
            }
            
            case 0:
                back = true;
                break;
                
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
        }
    }
}

// Player Management submenu
void playerManagementMenu(Tournament& tournament) {
    int choice;
    bool back = false;
    
    while (!back) {
        clearScreen();
        cout << "\n========================================" << endl;
        cout << "       PLAYER MANAGEMENT" << endl;
        cout << "========================================" << endl;
        cout << "1. Register Player" << endl;
        cout << "2. View All Players" << endl;
        cout << "3. View Player Details" << endl;
        cout << "4. Search Player by ID" << endl;
        cout << "5. Search Player by Name" << endl;
        cout << "6. Update Player" << endl;
        cout << "7. Delete Player" << endl;
        cout << "8. Assign Player to Team" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                clearScreen();
                string name, role;
                int age;
                cout << "Enter player name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter age: ";
                cin >> age;
                cout << "Enter role (Batsman/Bowler/All-rounder/Wicketkeeper): ";
                cin.ignore();
                getline(cin, role);
                tournament.registerPlayer(name, age, role);
                pauseScreen();
                break;
            }
            
            case 2:
                clearScreen();
                tournament.displayAllPlayers();
                pauseScreen();
                break;
                
            case 3: {
                clearScreen();
                int playerID;
                cout << "Enter Player ID: ";
                cin >> playerID;
                tournament.displayPlayer(playerID);
                pauseScreen();
                break;
            }
            
            case 4: {
                clearScreen();
                int playerID;
                cout << "Enter Player ID: ";
                cin >> playerID;
                tournament.searchPlayerByID(playerID);
                pauseScreen();
                break;
            }
            
            case 5: {
                clearScreen();
                string name;
                cout << "Enter Player Name: ";
                cin.ignore();
                getline(cin, name);
                tournament.searchPlayerByName(name);
                pauseScreen();
                break;
            }
            
            case 6: {
                clearScreen();
                int playerID;
                cout << "Enter Player ID to update: ";
                cin >> playerID;
                tournament.updatePlayer(playerID);
                pauseScreen();
                break;
            }
            
            case 7: {
                clearScreen();
                int playerID;
                cout << "Enter Player ID to delete: ";
                cin >> playerID;
                tournament.deletePlayer(playerID);
                pauseScreen();
                break;
            }
            
            case 8: {
                clearScreen();
                int playerID, teamID;
                cout << "Enter Player ID: ";
                cin >> playerID;
                cout << "Enter Team ID: ";
                cin >> teamID;
                tournament.assignPlayerToTeam(playerID, teamID);
                pauseScreen();
                break;
            }
            
            case 0:
                back = true;
                break;
                
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
        }
    }
}

// Fixture submenu
void fixtureMenu(Tournament& tournament) {
    int choice;
    bool back = false;
    
    while (!back) {
        clearScreen();
        cout << "\n========================================" << endl;
        cout << "       TOURNAMENT FIXTURES" << endl;
        cout << "========================================" << endl;
        cout << "1. Generate Round-Robin Fixtures" << endl;
        cout << "2. View All Fixtures" << endl;
        cout << "3. View Upcoming Fixtures" << endl;
        cout << "4. View Completed Matches" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                clearScreen();
                tournament.generateRoundRobinFixtures();
                pauseScreen();
                break;
                
            case 2:
                clearScreen();
                tournament.displayAllFixtures();
                pauseScreen();
                break;
                
            case 3:
                clearScreen();
                tournament.displayUpcomingFixtures();
                pauseScreen();
                break;
                
            case 4:
                clearScreen();
                tournament.displayCompletedMatches();
                pauseScreen();
                break;
                
            case 0:
                back = true;
                break;
                
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
        }
    }
}

// Search and Reports submenu
void searchAndReports(Tournament& tournament) {
    int choice;
    bool back = false;
    
    while (!back) {
        clearScreen();
        cout << "\n========================================" << endl;
        cout << "       SEARCH AND REPORTS" << endl;
        cout << "========================================" << endl;
        cout << "1. Search Player by ID" << endl;
        cout << "2. Search Player by Name" << endl;
        cout << "3. View Points Table" << endl;
        cout << "4. View Top Run Scorers" << endl;
        cout << "5. View Top Wicket Takers" << endl;
        cout << "6. View Team Statistics" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                clearScreen();
                int playerID;
                cout << "Enter Player ID: ";
                cin >> playerID;
                tournament.searchPlayerByID(playerID);
                pauseScreen();
                break;
            }
            
            case 2: {
                clearScreen();
                string name;
                cout << "Enter Player Name: ";
                cin.ignore();
                getline(cin, name);
                tournament.searchPlayerByName(name);
                pauseScreen();
                break;
            }
            
            case 3:
                clearScreen();
                tournament.displayPointsTable();
                pauseScreen();
                break;
                
            case 4:
                clearScreen();
                tournament.displayTopRunScorers();
                pauseScreen();
                break;
                
            case 5:
                clearScreen();
                tournament.displayTopWicketTakers();
                pauseScreen();
                break;
                
            case 6:
                clearScreen();
                tournament.displayAllTeams();
                pauseScreen();
                break;
                
            case 0:
                back = true;
                break;
                
            default:
                cout << "Invalid choice." << endl;
                pauseScreen();
        }
    }
}

// Clear screen (cross-platform)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Pause screen and wait for user input
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}
