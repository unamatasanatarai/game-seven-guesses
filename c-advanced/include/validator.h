#ifndef VALIDATOR_H
#define VALIDATOR_H

void usage(const char *progname);
int validate_args(int argc, char *argv[], int *min, int *max,
                  int *max_attempts);

#endif
