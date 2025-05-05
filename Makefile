# Makefile for C++ CLI Game

# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17 -I include -I include/core -I include/gameplay -I include/gameplay/effects -I include/system -I include/utils -I include/core/characters -I include/exceptions

# Directories
SRC_DIR = src
OBJ_DIR = bin
BIN_DIR = bin
DATA_DIR = data
INCLUDE_DIR = include

# Target executable
TARGET = $(BIN_DIR)/game

# Source files
SRCS = $(shell find $(SRC_DIR) -name '*.cpp')
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# Main targets
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJS)
	@$(CXX) $(CXXFLAGS) $^ -o $@

# Compile source files into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the game
run: all
	@$(TARGET)

# Run the game using Valgrind
valgrind: all
	valgrind --leak-check=full --track-origins=yes $(TARGET)

# Clean up generated files
clean:
	@rm -rf $(OBJ_DIR) $(BIN_DIR) valgrind.log

# Rebuild everything from scratch
rebuild: clean all

.PHONY: all clean rebuild run directories valgrind
