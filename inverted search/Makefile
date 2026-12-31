# ============================================================
#  Makefile — Inverted Search Engine
#  Author  : KRISHNAPRIYA P
#  id      :26018_096
# ============================================================

# Compiler and flags
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g

# Output binary name
TARGET  = inverted_search

# Source files
SRCS    = main.c \
          create_search.c \
          operations.c \
          display_save.c \
          update.c

# Object files (auto-derived from SRCS)
OBJS    = $(SRCS:.c=.o)

# Header dependency
DEPS    = invert.h

# ============================================================
# Default target — build the binary
# ============================================================
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful --> ./$(TARGET) <file1.txt> <file2.txt> ..."

# ============================================================
# Compile each .c file to .o
# ============================================================
%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

# ============================================================
# Create sample test files and run a quick demo
# ============================================================
test: $(TARGET)
	@echo "Hi Emertxe to welcome"  > /tmp/file1.txt
	@echo "hi are how hello you"   > /tmp/file2.txt
	@echo "am are fine how i you"  > /tmp/file3.txt
	@echo "--- Running with sample files ---"
	@echo "1\n2\n3\nhow\n5\ntest_db.txt\n6" | \
		./$(TARGET) /tmp/file1.txt /tmp/file2.txt /tmp/file3.txt || true

# ============================================================
# Remove object files, binary, and saved databases
# ============================================================
clean:
	rm -f $(OBJS) $(TARGET) *.txt
	@echo "Cleaned."

# Declare non-file targets
.PHONY: all clean test