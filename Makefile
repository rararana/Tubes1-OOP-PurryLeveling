# Makefile for C++ CLI Game

# Compiler settings
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I include

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
DATA_DIR = data
INCLUDE_DIR = include

# Target executable
TARGET = $(BIN_DIR)/game

# Source files
SRCS = $(wildcard $(SRC_DIR)/core/*.cpp) \
       $(wildcard $(SRC_DIR)/gameplay/*.cpp) \
       $(wildcard $(SRC_DIR)/system/*.cpp) \
       $(wildcard $(SRC_DIR)/utils/*.cpp) \
       $(SRC_DIR)/Main.cpp
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Main targets
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJ_DIR)/core $(OBJ_DIR)/gameplay $(OBJ_DIR)/system $(OBJ_DIR)/utils
	@mkdir -p $(BIN_DIR)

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

# Clean up generated files
clean:
	@rm -rf $(OBJ_DIR) $(BIN_DIR)

# Rebuild everything from scratch
rebuild: clean all

.PHONY: all clean rebuild run directories
