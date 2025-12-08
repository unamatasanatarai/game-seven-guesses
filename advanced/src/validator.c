#include "validator.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void usage(const char *progname) {
  fprintf(stderr, "Usage: %s min max max_attempts\n", progname);
  fprintf(stderr,
          "  min:          the lower bound, positive, lesser than max\n");
  fprintf(stderr,
          "  max:          the upper bound, positive, greater than min\n");
  fprintf(stderr, "  max_attempts: maximum attempts, greater than 0\n");
}

int validate_args(int argc, char *argv[], int *min, int *max,
                  int *max_attempts) {
  if (argc != 4)
    return 0;

  *min = atoi(argv[1]);
  *max = atoi(argv[2]);
  *max_attempts = atoi(argv[3]);

  if (*min < 0 || *min >= *max || *max < 1 || *max_attempts < 1) {
    return 0;
  }
  return 1;
}
