# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2

# Code formatter (can be overridden, e.g., make CLANG_FORMAT=clang-format-mp-20)
# Auto-detect MacPorts clang-format or use system default
CLANG_FORMAT ?= $(shell command -v clang-format-mp-20 2>/dev/null || command -v /opt/local/bin/clang-format-mp-20 2>/dev/null || echo clang-format)

# Target executable and source files
TARGET = game
SRC = game.c validator.c rnd.c

# Default target: build the game
all: $(TARGET)

# Build the game executable
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Run the game with default parameters (1-100 range, 7 attempts)
run: $(TARGET)
	./$(TARGET) 1 100 7

# Clean up compiled files
clean:
	rm -f $(TARGET)

# Format source code using clang-format (LLVM style)
format:
	@command -v $(CLANG_FORMAT) >/dev/null 2>&1 || { \
		echo "Error: $(CLANG_FORMAT) not found!"; \
		echo "Please install clang-format or set CLANG_FORMAT variable"; \
		echo "Example: make CLANG_FORMAT=clang-format-mp-20 format"; \
		exit 1; \
	}
	$(CLANG_FORMAT) -i -style=LLVM *.c *.h
	@echo "Code formatted successfully!"

# Check if source code needs formatting (non-zero exit if changes needed)
check-format:
	@command -v $(CLANG_FORMAT) >/dev/null 2>&1 || { \
		echo "Error: $(CLANG_FORMAT) not found!"; \
		echo "Please install clang-format"; \
		exit 1; \
	}
	@for file in *.c *.h; do \
		if [ -f "$$file" ]; then \
			$(CLANG_FORMAT) -style=LLVM "$$file" | diff -u "$$file" - || { \
				echo "$$file needs formatting. Run 'make format' to fix."; \
				exit 1; \
			}; \
		fi; \
	done
	@echo "Code formatting is correct!"

# Declare phony targets (not actual files)
.PHONY: all clean run format check-format
