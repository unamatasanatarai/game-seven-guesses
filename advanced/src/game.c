#include "game.h"
#include "rnd.h"
#include "validator.h"
#include <stdio.h>
#include <stdlib.h>

static int validate_guess(int guess, int secret, int *min, int *max) {
  if (guess == secret) {
    printf("Winner!\n");
    return 1;
  }
  if (guess < secret) {
    printf("Go higher\n");
    *min = guess + 1;
  }
  if (guess > secret) {
    printf("Go lower\n");
    *max = guess - 1;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  if (!validate_args(argc, argv)) {
    usage(argv[0]);
    return 1;
  }
  int min = atoi(argv[1]);
  int max = atoi(argv[2]);
  int max_attempts = atoi(argv[3]);
  int history[max_attempts];

  seed();
  int secret = rnd(min, max);

  for (int i = 0; i < max_attempts; i++) {
    int guess = rnd(min, max);
    history[i] = guess;
    printf("Guess(%d/%d): %d: ", i+1, max_attempts, guess);

    if (validate_guess(guess, secret, &min, &max)) {
      return 0;
    }
  }
  printf("Max attemts exceeded. The answer was: %d\n", secret);
  return 0;
}
