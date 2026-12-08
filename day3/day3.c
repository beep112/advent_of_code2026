#include "day3.h"
#include <string.h>
int main(int argc, char **argv) {

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filepath>", argv[0]);
  }

  FILE *file_handle = fopen(argv[1], "r");

  if (file_handle == NULL) {
    fprintf(stderr, "Could't open the file %s", argv[1]);
  }
  char buffer[BUF_LEN];
  int length = 0;

  // read the first line to determine the dimension of the square grid
  if (fgets(buffer, BUF_LEN, file_handle) != NULL) {
    buffer[strcspn(buffer, "\r\n")] = '\0';
    length = strlen(buffer);
  }
  char *grid[length + 1];
  int index = 0;
  grid[index] = strdup(buffer);
  index++;

  // read all lines of the file
  while (fgets(buffer, BUF_LEN, file_handle) != NULL) {
    buffer[strcspn(buffer, "\r\n")] = '\0';
    grid[index] = strdup(buffer);
    index++;
  }

  // close file we not longer need to use it
  fclose(file_handle);

  int square_count = 0;
  // go through and count all the squares
  int i, j;
  for (i = 0; i < length; i++) {
    for (j = 0; j < length; j++) {
      square_count += count_squares_from_coordinate(grid, length, i, j);
    }
  }

  // free all the strdup() character arrays
  for (i = 0; i < length; i++) {
    free(grid[i]);
  }

  printf("FOUND: %d squares.\n", square_count);
  return 0;
}

/*
int count_squares_rotated_from_coordinates(char **grid, int grid_length, int i,
                                           int j) {
  int index = 1;
  // check the 90 degree rotated squares
  // we need some of of rotating a square
}
*/

int count_squares_from_coordinate(char **grid, int grid_length, int i, int j) {
  int diag = 1;
  int square_count = 0;
  while (i + diag < grid_length && j + diag < grid_length) {
    if (grid[i][j] == '#' && grid[i + diag][j + diag] == '#' &&
        grid[i][j + diag] == '#' && grid[i + diag][j] == '#') {
      square_count++;
    }
    // count_rotated_trees
    diag++;
  }
  return square_count;
}
