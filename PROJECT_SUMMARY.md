# Cricket Tournament Manager - P16

## 🏏 Project Summary

A complete **console-based Cricket Tournament Management System** (PSL Style) built in C++17 for Data Structures Lab Project. This project demonstrates the practical implementation and usage of 6 core data structures through a real-world cricket tournament management application.

## ✨ Key Features

- **Team Management**: Add, view, update, and delete teams
- **Player Registration**: Manage 1000+ player records efficiently
- **Smart Search**: Search players by ID (AVL Tree) or Name (Hash Table)
- **Fixture Generation**: Automatic round-robin scheduling using Circular Queue
- **Live Match Scoring**: Ball-by-ball scoring with cricket rules
- **Undo Functionality**: Revert last ball using Stack
- **Tournament Standings**: Points table with Net Run Rate calculation
- **Player Leaderboards**: Top 10 run scorers and wicket takers (Max Heap)
- **Data Persistence**: Save and load data from files

## 🗂️ Data Structures Implemented

| Data Structure | Purpose | Key Operations | Time Complexity |
|---|---|---|---|
| **AVL Tree** | Player management by ID | Insert, Search, Delete | O(log n) |
| **Hash Table** | Player search by name | Insert, Search | O(1) average |
| **Singly Linked List** | Team match history | Insert, Display | O(n) |
| **Circular Queue** | Tournament fixtures | Enqueue, Dequeue | O(1) |
| **Stack** | Ball-by-ball undo | Push, Pop | O(1) |
| **Max Heap** | Top players leaderboard | Insert, Extract Max | O(log n) |

## 🚀 Technologies

- **Language**: C++17
- **Compiler**: g++ (MinGW/GCC)
- **Standard**: ISO C++ Standard 2017
- **Dependencies**: None (Standard library only)
- **Platform**: Cross-platform (Windows, Linux, macOS)

## 📁 Project Structure

```
DSA Project/
│
├── include/              # Header files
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
├── src/                  # Implementation files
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
├── data/                 # Data files
│
├── docs/                 # Documentation
│   ├── VIVA_GUIDE.txt
│   ├── COMPLEXITY_ANALYSIS.txt
│   ├── TEST_CASES.txt
│   ├── QUICK_START.txt
│   └── INSTALLATION_GUIDE.txt
│
├── Makefile              # Build automation
├── README.txt            # Detailed readme
├── .gitignore           # Git ignore rules
└── PROJECT_SUMMARY.md   # This file
```

## 🛠️ Installation & Compilation

### Prerequisites
- g++ compiler with C++17 support
- Make (optional, for using Makefile)

### Quick Start

```bash
# Clone or navigate to project directory
cd "C:\Users\AHB\Desktop\DSA Project"

# Option 1: Using Makefile
make
./cricket_manager

# Option 2: Manual compilation
g++ -std=c++17 -Iinclude src/*.cpp -o cricket_manager
./cricket_manager

# Generate test dataset (1000+ players)
make generator
./dataset_generator
```

### For Windows Users
If g++ is not installed:
1. Install MinGW-W64 from: https://sourceforge.net/projects/mingw-w64/
2. Add to PATH: `C:\mingw-w64\mingw64\bin`
3. Restart terminal and compile

See `docs/INSTALLATION_GUIDE.txt` for detailed installation instructions.

## 📊 Complexity Analysis

| Operation | Data Structure | Time | Space |
|---|---|---|---|
| Register player | AVL Tree | O(log n) | O(1) |
| Search by ID | AVL Tree | O(log n) | O(1) |
| Search by name | Hash Table | O(1)* | O(1) |
| Add match history | Linked List | O(n) | O(1) |
| Generate fixtures | Circular Queue | O(t²) | O(t²) |
| Record ball | Stack | O(1) | O(1) |
| Undo ball | Stack | O(1) | O(1) |
| Top 10 players | Max Heap | O(n + k log n) | O(n) |
| Sort points table | Quick Sort | O(n log n) | O(log n) |

*Average case

## 🧪 Testing

The project includes:
- **15 Test Cases** covering all data structures
- **Dataset Generator** for 1000+ player records
- **Performance Testing** with large datasets
- **Edge Case Handling** (empty inputs, invalid data, etc.)

Run tests: See `docs/TEST_CASES.txt`

## 🎓 Learning Outcomes

This project demonstrates:
1. **Manual implementation** of complex data structures
2. **Self-balancing trees** (AVL rotations: LL, RR, LR, RL)
3. **Hash collision handling** (separate chaining)
4. **Stack applications** (undo functionality)
5. **Heap operations** (heapify, extract max)
6. **Sorting algorithms** (Quick Sort implementation)
7. **Algorithm complexity analysis** (time & space)
8. **Memory management** (dynamic allocation, destructors)
9. **Object-oriented design** (classes, encapsulation)
10. **Real-world application** of data structures

## 📝 Key Algorithms

### AVL Tree Rotations
```
Right Rotation (LL):     Left Rotation (RR):
     y                        x
    / \                      / \
   x   T3    →             T1   y
  / \                          / \
 T1  T2                       T2  T3
```

### Quick Sort
- Divide and conquer sorting
- Sorts teams by points (descending) then NRR (descending)
- Average: O(n log n)

### Net Run Rate (NRR)
```
NRR = (Runs Scored / Overs Faced) - (Runs Conceded / Overs Bowled)
```

## 🎯 Project Highlights

- ✅ **Zero STL Containers**: All data structures built from scratch
- ✅ **Scalable**: Handles 1000+ player records efficiently
- ✅ **Memory Safe**: Proper destructors, no memory leaks
- ✅ **Well Documented**: Comprehensive comments and guides
- ✅ **Industry Standard**: Follows C++ best practices
- ✅ **Viva Ready**: Detailed explanation guides included

## 📚 Documentation

Complete documentation available in `docs/`:
1. **VIVA_GUIDE.txt** - Questions and answers for viva preparation
2. **COMPLEXITY_ANALYSIS.txt** - Detailed time/space analysis
3. **TEST_CASES.txt** - 15 comprehensive test cases
4. **QUICK_START.txt** - 5-minute quick start guide
5. **INSTALLATION_GUIDE.txt** - Compiler setup instructions

## 🤝 Contributing

This is an academic project. For improvements or issues:
1. Document the change needed
2. Test thoroughly
3. Update relevant documentation
4. Maintain coding style consistency

## 👥 Group Members

- [Student 1 Name] - [Roll Number] - [Contribution: e.g., AVL Tree, Hash Table]
- [Student 2 Name] - [Roll Number] - [Contribution: e.g., Linked List, Stack]
- [Student 3 Name] - [Roll Number] - [Contribution: e.g., Heap, Queue]
- [Student 4 Name] - [Roll Number] - [Contribution: e.g., Match Scoring, Testing]

## 📅 Development Timeline

- **Week 1**: Design and architecture planning
- **Week 2**: Basic data structures (AVL, Hash, Linked List)
- **Week 3**: Advanced structures (Stack, Queue, Heap)
- **Week 4**: Tournament logic and match scoring
- **Week 5**: Integration, testing, and documentation
- **Week 6**: Final testing and viva preparation

## 🏆 Course Information

- **Course**: CS216L - Data Structures Lab
- **Project**: P16 - Cricket Tournament Manager
- **Institution**: [Your University Name]
- **Semester**: Fall 2026
- **Instructor**: [Instructor Name]

## 📄 License

Educational use only - University Project 2026

## 🔗 Resources

- Project Repository: [Add GitHub URL]
- Demo Video: [Add YouTube/Drive link]
- Presentation: [Add link if applicable]

## 📞 Contact

For questions or clarifications:
- Email: [Your Email]
- GitHub: [Your GitHub]

---

## ⚡ Quick Commands

```bash
# Build main program
make

# Build dataset generator
make generator

# Clean build files
make clean

# Run program
./cricket_manager

# Generate test data
./dataset_generator
```

## 🎬 Demo Walkthrough

**5-Minute Demo Flow:**
1. ✅ Add 6 teams
2. ✅ Register 20+ players
3. ✅ Assign players to teams
4. ✅ Generate round-robin fixtures
5. ✅ Play a match with ball-by-ball scoring
6. ✅ Demonstrate undo functionality
7. ✅ View points table (Quick Sort)
8. ✅ View top 10 run scorers (Max Heap)
9. ✅ Search player by name (Hash Table)
10. ✅ Show team match history (Linked List)

---

**Built with 💻 by aspiring software engineers**

**Last Updated**: December 16, 2026
