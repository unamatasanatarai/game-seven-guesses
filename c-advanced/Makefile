# Compiler settings - Can be customized on the command line
CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2
CPPFLAGS ?= -Iinclude -MMD -MP
LDFLAGS ?=

# Directories
SRC_DIR := src
INC_DIR := include
BUILD_DIR := build
BIN_DIR := bin

# Files
TARGET := $(BIN_DIR)/game
SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Code formatter
CLANG_FORMAT ?= clang-format-mp-20

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ -o $@

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Format source code
format:
	@command -v $(CLANG_FORMAT) >/dev/null 2>&1 || { echo >&2 "$(CLANG_FORMAT) not found. Aborting."; exit 1; }
	$(CLANG_FORMAT) -i -style=LLVM $(SRC_DIR)/*.c $(INC_DIR)/*.h
	@echo "Code formatted successfully!"

# Check formatting
check-format:
	@command -v $(CLANG_FORMAT) >/dev/null 2>&1 || { echo >&2 "$(CLANG_FORMAT) not found. Aborting."; exit 1; }
	@for file in $(SRC_DIR)/*.c $(INC_DIR)/*.h; do \
		$(CLANG_FORMAT) -style=LLVM "$$file" | diff -u "$$file" - || { \
			echo "$$file needs formatting. Run 'make format' to fix."; \
			exit 1; \
		}; \
	done
	@echo "Code formatting is correct!"

# Run tests (placeholder)
test: $(TARGET)
	@echo "Running basic test..."
	./$(TARGET) 1 10 5
	@if ./$(TARGET) >/dev/null 2>&1; then \
		echo "Error: game should fail without args"; exit 1; \
	else \
		echo "Success: game handled missing args correctly"; \
	fi

# Include dependencies
-include $(DEPS)

.PHONY: all clean format check-format test
