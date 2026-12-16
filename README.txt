========================================
  CRICKET TOURNAMENT MANAGER (PSL STYLE)
  Data Structures Lab Project - P16
========================================

PROJECT OVERVIEW
----------------
A complete console-based Cricket Tournament Management System that demonstrates
the implementation and practical use of 6 core data structures:

1. AVL Tree - Player management by ID
2. Hash Table - Player search by name
3. Singly Linked List - Team match history
4. Circular Queue - Round-robin fixture generation
5. Stack - Ball-by-ball undo functionality
6. Max Heap - Top players leaderboard

FEATURES
--------
✓ Complete team management (add, view, update, delete)
✓ Player registration and management (1000+ records supported)
✓ AVL Tree-based player search by ID
✓ Hash Table-based player search by name
✓ Round-robin fixture generation using Circular Queue
✓ Ball-by-ball live match scoring
✓ Undo last ball functionality using Stack
✓ Match history for each team (Linked List)
✓ Points table with Net Run Rate calculation
✓ Quick Sort implementation for standings
✓ Top 10 run scorers (Max Heap)
✓ Top 10 wicket takers (Max Heap)
✓ File-based data persistence

TECHNOLOGIES
------------
- Programming Language: C++17
- Compiler: g++
- Interface: Console/Terminal (Menu-driven)
- Data Structures: Manually implemented (no STL containers)

GROUP MEMBERS
-------------
[Student 1 Name] - [Roll Number] - [Contribution]
[Student 2 Name] - [Roll Number] - [Contribution]
[Student 3 Name] - [Roll Number] - [Contribution]
[Student 4 Name] - [Roll Number] - [Contribution]

SYSTEM REQUIREMENTS
-------------------
- Operating System: Windows/Linux/macOS
- Compiler: g++ with C++17 support
- RAM: Minimum 512 MB
- Storage: 50 MB free space

PROJECT STRUCTURE
-----------------
CricketTournamentManager/
│
├── include/           # Header files (.h)
│   ├── Player.h
│   ├── Team.h
│   ├── AVLTree.h
│   ├── HashTable.h
│   ├── LinkedList.h
│   ├── MaxHeap.h
│   ├── CircularQueue.h
│   ├── Stack.h
│   ├── Match.h
│   └── Tournament.h
│
├── src/              # Implementation files (.cpp)
│   ├── main.cpp
│   ├── Player.cpp
│   ├── Team.cpp
│   ├── AVLTree.cpp
│   ├── HashTable.cpp
│   ├── LinkedList.cpp
│   ├── MaxHeap.cpp
│   ├── CircularQueue.cpp
│   ├── Stack.cpp
│   ├── Match.cpp
│   ├── Tournament.cpp
│   └── DatasetGenerator.cpp
│
├── data/             # Data files
│   ├── teams.txt
│   ├── players.txt
│   └── generated_players.txt
│
├── docs/             # Documentation
│
├── Makefile          # Build automation
└── README.txt        # This file

COMPILATION & EXECUTION
-----------------------

METHOD 1: Using Makefile (Recommended)
--------------------------------------
1. Open terminal in project directory
2. Compile: make
3. Run: ./cricket_manager

To build dataset generator:
   make generator
   ./dataset_generator

To clean build files:
   make clean

METHOD 2: Manual Compilation
----------------------------
Windows (using g++):
   g++ -std=c++17 -Iinclude src/*.cpp -o cricket_manager
   cricket_manager.exe

Linux/Mac:
   g++ -std=c++17 -Iinclude src/*.cpp -o cricket_manager
   ./cricket_manager

DATASET GENERATOR
-----------------
To generate 1000+ player records for testing:

1. Compile: g++ -std=c++17 -Iinclude src/DatasetGenerator.cpp -o dataset_generator
2. Run: ./dataset_generator
3. Enter number of players (minimum 1000)
4. Output: data/generated_players.txt

This dataset is used to demonstrate:
- AVL Tree performance with large data
- Hash Table collision handling
- Search efficiency on 1000+ records

HOW TO USE
----------
1. Start the application
2. Main Menu Options:
   - Team Management: Add, view, update teams
   - Player Management: Register, search players
   - Tournament Fixtures: Generate round-robin schedule
   - Live Match Scoring: Record ball-by-ball scores
   - Points Table: View tournament standings with NRR
   - Top Run Scorers: View top 10 batsmen
   - Top Wicket Takers: View top 10 bowlers
   - Save Data: Persist data to files

TYPICAL WORKFLOW
----------------
1. Add 6 teams (PSL style: Karachi, Lahore, Islamabad, etc.)
2. Register players (minimum 11 per team)
3. Assign players to teams
4. Generate round-robin fixtures
5. Conduct matches with ball-by-ball scoring
6. View points table and leaderboards
7. Save tournament data

DATA STRUCTURES EXPLAINED
--------------------------

1. AVL TREE (Player Management)
   - Purpose: Fast player search by ID
   - Operations: Insert, Search, Delete in O(log n)
   - Balancing: Automatic LL, RR, LR, RL rotations
   - Why AVL?: Self-balancing ensures consistent performance

2. HASH TABLE (Name Search)
   - Purpose: Quick player lookup by name
   - Hash Function: Sum of ASCII values mod table size
   - Collision Handling: Separate chaining (linked lists)
   - Time Complexity: O(1) average case

3. SINGLY LINKED LIST (Match History)
   - Purpose: Store team's previous matches
   - Operations: Insert at end, Display, Search
   - Why Linked List?: Dynamic size, sequential access
   - Each node: Match ID, opponent, result, runs

4. CIRCULAR QUEUE (Fixtures)
   - Purpose: Manage tournament fixtures
   - Operations: Enqueue, Dequeue, Display
   - Circular: Uses modulo arithmetic
   - Capacity: 100 fixtures

5. STACK (Undo Ball)
   - Purpose: Undo last ball in match
   - Operations: Push (save state), Pop (restore state)
   - Implementation: Linked list based
   - Saves: Runs, wickets, overs, player stats

6. MAX HEAP (Leaderboards)
   - Purpose: Top 10 players by runs/wickets
   - Operations: Insert, Extract Max, Heapify
   - Why Heap?: Efficient top-k extraction
   - Time: Insert O(log n), Extract O(log n)

QUICK SORT (Points Table)
--------------------------
- Custom implementation (no STL sort)
- Sorts teams by: Points (desc) → NRR (desc)
- Algorithm: Divide and conquer
- Time Complexity: O(n log n) average

NET RUN RATE (NRR)
------------------
Formula:
   NRR = (Total Runs Scored / Total Overs Faced)
         - (Total Runs Conceded / Total Overs Bowled)

Higher NRR = Better run rate
Used as tiebreaker when points are equal

TESTING GUIDE
-------------
Test Cases to Demonstrate:

1. AVL Tree:
   - Insert 1000+ players
   - Search by ID (fast lookup)
   - Delete players (tree rebalances)

2. Hash Table:
   - Search players by name
   - Handle collisions (multiple players, same hash)
   - Display hash table structure

3. Linked List:
   - Add match to team history
   - Display complete history
   - Search specific match

4. Circular Queue:
   - Generate fixtures for 6 teams
   - Display upcoming matches
   - Mark fixtures as completed

5. Stack:
   - Record balls in a match
   - Undo last ball (restore previous state)
   - Verify scoreboard accuracy

6. Max Heap:
   - Insert player statistics
   - Display top 10 run scorers
   - Display top 10 wicket takers

7. Quick Sort:
   - View points table (sorted by points & NRR)

KNOWN LIMITATIONS
-----------------
- File loading/saving is simplified (basic implementation)
- Match scoring is simplified (no detailed player tracking per ball)
- No validation for some edge cases (focus is on data structures)
- Console interface only (no GUI)

VIVA PREPARATION
----------------
Be ready to explain:
1. Why each data structure was chosen
2. How AVL rotations work (LL, RR, LR, RL)
3. Hash function and collision handling
4. How undo stack saves/restores state
5. Heap property and heapify process
6. Quick Sort partitioning
7. Time and space complexity of operations
8. Dry run of any algorithm with example

GIT REPOSITORY
--------------
GitHub: [Add your repository URL]
Branch: main
Commits: [Minimum 15 commits required]

VIDEO DEMONSTRATION
-------------------
Demo Video: [Add YouTube/Drive link]
Duration: 10-15 minutes
Content: Show all features working

CONTRIBUTORS
------------
This project was developed as part of CS216L - Data Structures Lab
University: [Your University Name]
Semester: Fall 2026
Instructor: [Instructor Name]

CONTACT
-------
For questions or issues:
Email: [Your email]
GitHub Issues: [Repository issues page]

LICENSE
-------
Educational use only - University Project

========================================
        END OF README
========================================
