#ifndef DAY3_H
#define DAY3_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUF_LEN 512

int count_squares_from_coordinate(char **grid, int grid_length, int i, int j);
int count_squares_rotated_from_coordinates(char **grid, int grid_length, int i,
                                           int j);
#endif
