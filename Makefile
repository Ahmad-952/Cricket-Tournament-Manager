# Makefile for Cricket Tournament Manager
# Compiler: g++
# Standard: C++17

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude
TARGET = cricket_manager
GENERATOR = dataset_generator

# Source files
SOURCES = src/main.cpp \
          src/Player.cpp \
          src/Team.cpp \
          src/AVLTree.cpp \
          src/HashTable.cpp \
          src/LinkedList.cpp \
          src/MaxHeap.cpp \
          src/CircularQueue.cpp \
          src/Stack.cpp \
          src/Match.cpp \
          src/Tournament.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Default target - build main program
all: $(TARGET)

# Build main program
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build successful!"
	@echo "Run with: ./$(TARGET)"

# Build dataset generator
generator: src/DatasetGenerator.cpp
	$(CXX) $(CXXFLAGS) -o $(GENERATOR) src/DatasetGenerator.cpp
	@echo "Dataset generator built successfully!"
	@echo "Run with: ./$(GENERATOR)"

# Compile individual object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) $(GENERATOR)
	@echo "Cleaned build files."

# Run the program
run: $(TARGET)
	./$(TARGET)

# Run dataset generator
generate: generator
	./$(GENERATOR)

# Help
help:
	@echo "Cricket Tournament Manager - Makefile Commands"
	@echo "=============================================="
	@echo "make          - Build the main program"
	@echo "make generator - Build the dataset generator"
	@echo "make run      - Build and run the main program"
	@echo "make generate - Build and run dataset generator"
	@echo "make clean    - Remove all build files"
	@echo "make help     - Show this help message"

.PHONY: all clean run generate help generator
