
# File Name: Makefile
# Author Name: Arpit Patel
# Created: 09 June, 2025

# Compiler and flags
CC = gcc
AR = ar
CFLAGS = -Wall -g -I$(SRC_DIR)/include

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin
LIB_DIR = lib

# Output binary
TARGET = $(BIN_DIR)/main
LIB_NAME = libserver.a
LIB_TARGET = $(LIB_DIR)/$(LIB_NAME)

# Source files
SRC_FILES := $(shell find $(SRC_DIR) -name '*.c')
MAIN_SRC := $(filter %/main.c, $(SRC_FILES))
LIB_SRC := $(filter-out $(MAIN_SRC), $(SRC_FILES))

# Object files
MAIN_OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(MAIN_SRC))
LIB_OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(LIB_SRC))

# Default target
all: $(TARGET)

# Link main with static library
$(TARGET): $(MAIN_OBJ) $(LIB_TARGET)
	@mkdir -p $(BIN_DIR)
	@$(CC) $(CFLAGS) -o $@ $(MAIN_OBJ) -L$(LIB_DIR) -lserver

# Build static library
$(LIB_TARGET): $(LIB_OBJ)
	@mkdir -p $(LIB_DIR)
	$(AR) rcs $@ $^

#Compile all .c to .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Run
run: $(TARGET)
	./$(TARGET)
	
# Clean
clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR) $(LIB_DIR)

# Rebuild
rebuild: clean all

# Declare phony targets (they aren't files)
.PHONY: all clean rebuild run


