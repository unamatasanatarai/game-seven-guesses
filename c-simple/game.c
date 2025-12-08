#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void seed_rng() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  unsigned int seed = (unsigned int)(ts.tv_sec ^ ts.tv_nsec);

  srand(seed);
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    printf("Usage: %s low high max_attempts\n", argv[0]);
    return 1;
  }
  unsigned int lo = atoi(argv[1]);
  unsigned int hi = atoi(argv[2]);
  unsigned int max_attempts = atoi(argv[3]);

  if (lo < 0) {
    printf("Min must be >= 0");
    return 1;
  }

  if (lo >= hi) {
    printf("Min must be < max");
    return 1;
  }

  if (max_attempts <= 0) {
    printf("max attempts must be > 0");
    return 1;
  }

  seed_rng();
  unsigned int secret = rand() % (hi - lo + 1) + lo;

  while (max_attempts--) {
    unsigned int guess = rand() % (hi - lo + 1) + lo;
    printf("Guess: %d: ", guess);

    if (guess == secret) {
      printf("Winner!\n");
      return 0;
    }

    if (guess < secret) {
      printf("Go higher");
      lo = guess + 1;
    }
    if (guess > secret) {
      printf("Go lower");
      hi = guess - 1;
    }
    printf("\nNew setup. min: %d, max:%d\n", lo, hi);
  }
  printf("Max attemts exceded. The answer was: %d\n", secret);
  return 0;
}
