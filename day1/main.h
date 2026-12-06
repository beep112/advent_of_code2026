#ifndef MAIN_H
#define MAIN_H
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARR_LEN 4
#define MAX_NUM_IDX 0
#define MAX_COUNT_IDX 1
#define MIN_NUM_IDX 2
#define MIN_COUNT_IDX 3
void update_maxes(int *min_max1, int *min_max2, int *min_max3, int current,
                  int count);

#endif
