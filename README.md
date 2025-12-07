# Seven Guesses

An automated number guessing game written in C that demonstrates a binary search-like algorithm for finding a secret number within a specified range.

## Game Description

**Seven Guesses** is a command-line game where the computer plays against itself. The program generates a random secret number within a user-defined range, then attempts to guess it using a smart algorithm that narrows down the search space with each attempt.

Unlike traditional guessing games where a human player makes guesses, this implementation showcases an automated solver that:
- Makes random guesses within the current valid range
- Adjusts the search boundaries based on feedback (higher/lower)
- Continues until it finds the answer or exhausts the maximum number of attempts

The game is perfect for understanding:
- Random number generation with high-quality seeding
- Binary search optimization concepts
- Command-line argument parsing in C
- Basic game loop implementation

## How It Works

1. **Initialization**: The program generates a secret number within your specified range using a high-quality random seed based on monotonic clock time
2. **Guessing Loop**: For each attempt:
   - Generate a random guess within the current valid range
   - Compare the guess to the secret number
   - If correct: celebrate and exit
   - If too low: adjust the minimum boundary upward
   - If too high: adjust the maximum boundary downward
3. **Outcome**: Either the secret is found (winner!) or attempts are exhausted (game over)

## Installation

### Prerequisites
- GCC compiler (or any C compiler)
- Make (optional, for using the Makefile)

### Compilation

**Using Make:**
```bash
make
```

**Manual compilation:**
```bash
gcc -Wall -Wextra -O2 game.c -o game
```

## Usage

The game requires three command-line arguments:

```bash
./game <low> <high> <max_attempts>
```

### Parameters

- `low`: Minimum value of the range (must be ≥ 0)
- `high`: Maximum value of the range (must be > low)
- `max_attempts`: Maximum number of guessing attempts allowed (must be > 0)

### Examples

**Classic "Seven Guesses" (1-100 range, 7 attempts):**
```bash
./game 1 100 7
```

**Easy mode (smaller range):**
```bash
./game 1 50 10
```

**Hard mode (larger range, fewer attempts):**
```bash
./game 1 1000 5
```

**Quick test run using Make:**
```bash
make run
```
This runs the default configuration: `./game 1 100 7`

## Sample Output

```
Guess: 42: Go higher
New setup. min: 43, max:100
Guess: 73: Go lower
New setup. min: 43, max:72
Guess: 58: Go higher
New setup. min: 59, max:72
Guess: 65: Winner!
```

Or if attempts are exhausted:
```
Guess: 42: Go higher
New setup. min: 43, max:100
Guess: 73: Go lower
New setup. min: 43, max:72
...
Max attemts exceded. The answer was: 67
```

## Technical Details

### Random Number Generation
The program uses a sophisticated seeding mechanism:
- Calls `clock_gettime(CLOCK_MONOTONIC, &ts)` for high-resolution time
- Combines seconds and nanoseconds with XOR operation
- Provides better randomness than simple `time(NULL)` seeding

### Algorithm Efficiency
While the guessing is random within the current range, the boundary adjustment mimics binary search behavior:
- Each incorrect guess eliminates roughly half of the remaining possibilities
- With 7 attempts, you can theoretically search a range of 2^7 = 128 numbers
- The 1-100 range with 7 attempts is well-balanced for success

### Code Structure
- `seed_rng()`: Initializes the random number generator with high-quality seed
- `main()`: Handles argument parsing, validation, game loop, and output

## Code Formatting

This project uses **clang-format** with the LLVM style for consistent code formatting.

### Installing clang-format

Install clang-format using your preferred package manager (Homebrew, MacPorts, etc.).

### Formatting Commands

**Format all source files:**
```bash
make format
```

**If using a different clang-format binary (e.g., clang-format-mp-20):**
```bash
make CLANG_FORMAT=clang-format-mp-20 format
```

**Check if code needs formatting:**
```bash
make check-format
```

The formatter ensures:
- Consistent indentation (2 spaces)
- Proper brace placement
- Aligned function declarations
- Standardized spacing around operators
- Clean, readable code structure

## Building and Cleaning

**Build the executable:**
```bash
make all
```

**Run the game:**
```bash
make run
```

**Clean up compiled files:**
```bash
make clean
```

## Error Handling

The program validates all inputs and provides helpful error messages:
- Missing arguments: Shows usage instructions
- Invalid range: "Min must be < max"
- Negative minimum: "Min must be >= 0"
- Invalid attempts: "max attempts must be > 0"

## License

This is a simple educational project. Feel free to use, modify, and distribute as needed.

## Author

Created as a demonstration of automated game-playing algorithms in C.
