# Seven Guesses Game

A simple number guessing game written in C.

## Project Structure

- `src/`: Source files (`.c`)
- `include/`: Header files (`.h`)
- `build/`: Intermediate object files (created during build)
- `bin/`: Final executable (created during build)

## Prerequisites

- GCC compiler
- Make

## Building

To build the game:

```bash
make
```

The executable will be placed in `bin/game`.

## Running

Usage:
```bash
./bin/game <min> <max> <max_attempts>
```

Example:
```bash
./bin/game 1 100 7
```

## Testing

To run the basic test suite:

```bash
make test
```

## Formatting

To format the code using `clang-format`:

```bash
make format
```

To check if code is correctly formatted:

```bash
make check-format
```
