# Compiler
CC := g++

# Directories
SRC_DIR := src
INC_DIR := inc
OBJ_DIR := obj

# Target executable
TARGET := app

# Optional CSerialPort root
CSERIAL_DIR := /home/luigi/CSerialPort

# Enable CSerialPort (0 = disabled, 1 = enabled)
USE_CSERIAL ?= 1

# Find all source files
SRCS := $(wildcard $(SRC_DIR)/*.c)

# Generate object file names
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Base compiler flags
CFLAGS := -Wall -Wextra -std=c11 -I$(INC_DIR)

# SDL2 flags
CFLAGS += $(shell sdl2-config --cflags)
LDFLAGS := $(shell sdl2-config --libs) -lSDL2_ttf -lm

# CSerialPort flags (conditionally added)
ifeq ($(USE_CSERIAL),1)
	CFLAGS += -I$(CSERIAL_DIR)/bindings/c/
	LDFLAGS += -L$(CSERIAL_DIR)/bindings/c/bin/lib/ -lcserialport

endif

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compile source files into object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Create object directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Phony targets
.PHONY: all clean

