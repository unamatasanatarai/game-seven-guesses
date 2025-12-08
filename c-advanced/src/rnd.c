#include "rnd.h"
#include <stdlib.h>
#include <time.h>

void rnd_seed() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);

  unsigned int seed = (unsigned int)(ts.tv_sec ^ ts.tv_nsec);

  srand(seed);
}

int rnd(int min, int max) { return min + rand() % (max - min + 1); }
