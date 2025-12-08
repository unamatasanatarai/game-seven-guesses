#include "validator.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void usage(const char *progname) {
  printf("Usage: %s min max max_attempts\n", progname);
  printf("  min:          the lower bound, positive, lesser than max\n");
  printf("  max:          the upper bound, positive, greater than min\n");
  printf("  max_attempts: maximum attempts, greater than 0\n");
}

int validate_args(int argc, char *argv[]) {
  if (argc != 4)
    return 0;

  int min = atoi(argv[1]);
  int max = atoi(argv[2]);
  int max_attempts = atoi(argv[3]);

  if (min < 0 || min >= max || max < 1 || max_attempts < 1 || min < INT_MIN ||
      min > INT_MAX || max < INT_MIN || max > INT_MAX ||
      max_attempts < INT_MIN || max_attempts > INT_MAX) {
    return 0;
  }
  return 1;
}
