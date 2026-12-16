#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// Arrays for generating random player names
string firstNames[] = {
    "Babar", "Mohammad", "Shaheen", "Hasan", "Shadab", "Fakhar", "Imad",
    "Haris", "Sarfaraz", "Ahmed", "Asif", "Junaid", "Wahab", "Usman",
    "Kamran", "Shoaib", "Yasir", "Faheem", "Shan", "Abdullah", "Haider",
    "Khushdil", "Sohaib", "Zaman", "Naseem", "Shahnawaz", "Zahid", "Fawad",
    "Iftikhar", "Imran", "Wasim", "Waqar", "Saeed", "Younis", "Misbah",
    "Azhar", "Salman", "Sohail", "Aamer", "Amir", "Bilal", "Danish",
    "Ehsan", "Hamza", "Kashif", "Majid", "Nauman", "Raza", "Saim", "Zafar"
};

string lastNames[] = {
    "Azam", "Rizwan", "Afridi", "Ali", "Khan", "Zaman", "Wasim",
    "Rauf", "Shah", "Malik", "Akmal", "Akhtar", "Riaz", "Qadir",
    "Ahmed", "Hassan", "Hussain", "Butt", "Shafiq", "Latif", "Maqsood",
    "Irfan", "Nawaz", "Baig", "Mehmood", "Saleem", "Rashid", "Hafeez",
    "Yousuf", "Raja", "Anwar", "Ijaz", "Inzamam", "Miandad", "Javed",
    "Zaheer", "Mushtaq", "Razzaq", "Sami", "Tanvir", "Shoaib", "Sadiq"
};

string roles[] = {
    "Batsman", "Bowler", "All-rounder", "Wicketkeeper"
};

// Function to generate random player name
string generatePlayerName() {
    int firstIndex = rand() % 50;
    int lastIndex = rand() % 42;
    return firstNames[firstIndex] + " " + lastNames[lastIndex];
}

// Function to generate random role
string generateRole() {
    return roles[rand() % 4];
}

int main() {
    // Seed random number generator
    srand(time(0));
    
    cout << "========================================" << endl;
    cout << "    CRICKET DATASET GENERATOR" << endl;
    cout << "========================================" << endl;
    
    int numPlayers;
    cout << "\nEnter number of players to generate (minimum 1000): ";
    cin >> numPlayers;
    
    if (numPlayers < 1000) {
        cout << "Warning: Generating at least 1000 players as per requirements." << endl;
        numPlayers = 1000;
    }
    
    cout << "\nGenerating " << numPlayers << " player records..." << endl;
    
    // Open output file
    ofstream outFile("data/generated_players.txt");
    
    if (!outFile.is_open()) {
        cout << "Error: Could not create output file." << endl;
        return 1;
    }
    
    // Write header
    outFile << numPlayers << endl;
    outFile << "# Format: PlayerID|Name|Age|TeamID|Role|TotalRuns|TotalWickets|MatchesPlayed" << endl;
    
    // Generate players
    int startID = 1001;
    for (int i = 0; i < numPlayers; i++) {
        int playerID = startID + i;
        string name = generatePlayerName();
        int age = 18 + (rand() % 20);           // Age between 18-37
        int teamID = -1;                        // No team assigned initially
        string role = generateRole();
        int totalRuns = rand() % 5000;          // Random runs 0-4999
        int totalWickets = rand() % 300;        // Random wickets 0-299
        int matchesPlayed = rand() % 100;       // Random matches 0-99
        
        // Write to file
        outFile << playerID << "|" << name << "|" << age << "|" << teamID << "|"
                << role << "|" << totalRuns << "|" << totalWickets << "|"
                << matchesPlayed << endl;
        
        // Show progress every 100 players
        if ((i + 1) % 100 == 0) {
            cout << "Generated " << (i + 1) << " players..." << endl;
        }
    }
    
    outFile.close();
    
    cout << "\n========================================" << endl;
    cout << "SUCCESS!" << endl;
    cout << "========================================" << endl;
    cout << "Generated " << numPlayers << " player records." << endl;
    cout << "File saved: data/generated_players.txt" << endl;
    cout << "\nThis dataset can be used to test:" << endl;
    cout << "- AVL Tree insertion and balancing" << endl;
    cout << "- Hash Table collision handling" << endl;
    cout << "- Large dataset searching" << endl;
    cout << "- Performance of data structures" << endl;
    cout << "========================================" << endl;
    
    // Generate sample teams
    cout << "\nGenerating sample teams..." << endl;
    ofstream teamFile("data/sample_teams.txt");
    
    string teamNames[] = {
        "Karachi Kings", "Lahore Qalandars", "Islamabad United",
        "Peshawar Zalmi", "Quetta Gladiators", "Multan Sultans"
    };
    
    string cities[] = {
        "Karachi", "Lahore", "Islamabad",
        "Peshawar", "Quetta", "Multan"
    };
    
    string coaches[] = {
        "Imran Tahir", "Aaqib Javed", "Johan Botha",
        "Mohammad Akram", "Moin Khan", "Andy Flower"
    };
    
    teamFile << "6" << endl;
    teamFile << "# Format: TeamID|TeamName|City|Coach" << endl;
    
    for (int i = 0; i < 6; i++) {
        teamFile << (i + 1) << "|" << teamNames[i] << "|"
                << cities[i] << "|" << coaches[i] << endl;
    }
    
    teamFile.close();
    cout << "Sample teams saved: data/sample_teams.txt" << endl;
    
    cout << "\n========================================" << endl;
    cout << "Dataset generation complete!" << endl;
    cout << "You can now load this data into your" << endl;
    cout << "Cricket Tournament Manager." << endl;
    cout << "========================================" << endl;
    
    return 0;
}
