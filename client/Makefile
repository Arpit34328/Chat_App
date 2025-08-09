
# File Name: Makefile
# Author Name: Arpit Patel
# Created: 09 June, 2025

CC = gcc
CFLAGS = -Wall -g -I$(SRC_DIR)/include

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Output
TARGET = $(BIN_DIR)/main

# Source files
SRC_FILES := $(shell find $(SRC_DIR) -name '*.c')
MAIN_SRC := $(filter %/main.c, $(SRC_FILES))
LIB_SRC := $(filter-out $(MAIN_SRC), $(SRC_FILES))

# Object files
MAIN_OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(MAIN_SRC))
LIB_OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(LIB_SRC))

# Default target
all: $(TARGET)

# Link object files
$(TARGET): $(MAIN_OBJ) $(LIB_OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Compile .c to .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $^ -o $@

# Run
run: $(TARGET)
	./$(TARGET)

# Clean
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Rebuild
rebuild: clean all

.PHONY: all clean rebuild run
