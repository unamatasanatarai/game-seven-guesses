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
  int min, max, max_attempts;
  if (!validate_args(argc, argv, &min, &max, &max_attempts)) {
    usage(argv[0]);
    return 1;
  }

  rnd_seed();
  int secret = rnd(min, max);

  for (int i = 0; i < max_attempts; i++) {
    int guess = rnd(min, max);
    printf("Guess(%d/%d): %d: ", i + 1, max_attempts, guess);

    if (validate_guess(guess, secret, &min, &max)) {
      return 0;
    }
  }
  printf("Max attempts exceeded. The answer was: %d\n", secret);
  return 0;
}
