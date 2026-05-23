# Makefile for College Management System
# Author: MiniMax Agent

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g
DEBUG_FLAGS = -DDEBUG

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = .
DATA_DIR = data
REPORT_DIR = reports

# Target executable
TARGET = college

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES)

# Include paths
INCLUDES = -I$(INC_DIR)

# Libraries
LDFLAGS =

# Default target
all: directories $(TARGET)
	@echo "Build complete! Run with: ./$(TARGET)"

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(DATA_DIR)
	@mkdir -p $(REPORT_DIR)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	@echo "Linking..."
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Created executable: $(TARGET)"

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo "Compiling: $<"
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning..."
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
	@echo "Clean complete!"

# Run the application
run: $(TARGET)
	@echo "Running College Management System..."
	./$(TARGET)

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: clean all
	@echo "Debug build complete!"

# Build with optimization
release: CXXFLAGS = -std=c++17 -O3 -Wall -Wextra
release: clean all
	@echo "Release build complete!"

# Generate compilation database (for IDE support)
compile_commands.json:
	@echo '[' > $@
	$(foreach src,$(SOURCES),echo '  {"directory": "$(shell pwd)", "command": "$(CXX) $(CXXFLAGS) $(INCLUDES) -c $(src) -o $(BUILD_DIR)/$(basename $(notdir $(src))).o", "file": "$(src)"}',' >> $@)
	@echo ']' >> $@
	@echo "Generated: $@"

# Help target
help:
	@echo "College Management System - Makefile Help"
	@echo ""
	@echo "Available targets:"
	@echo "  make all       - Build the project (default)"
	@echo "  make clean     - Remove build artifacts"
	@echo "  make run       - Build and run the application"
	@echo "  make debug     - Build with debug symbols"
	@echo "  make release   - Build with optimization"
	@echo "  make help      - Show this help message"
	@echo ""
	@echo "Compilation:"
	@echo "  g++ main.cpp -o college (manual compile)"

# Phony targets
.PHONY: all directories clean run debug release help compile_commands.json
