#include "day2.h"
/*
void init_mappings(int mappings[COLOR_CYCLE][COLOR_CYCLE]) {
  for (int i = 0; i < COLOR_CYCLE; i++) {
    for (int j = 0; j < COLOR_CYCLE; j++) {
      mappings[i][j] =
    }
  }
}
*/
Color get_color(char current) {
  switch (current) {
  case 'r':
    return RED;
  case 'o':
    return ORANGE;
  case 'y':
    return YELLOW;
  case 'g':
    return GREEN;
  case 'b':
    return BLUE;
  case 'v':
    return VIOLET;
  default:
    return SKIP;
  }
}

char color_to_char(Color current) {
  switch (current) {
  case RED:
    return 'r';
  case ORANGE:
    return 'o';
  case YELLOW:
    return 'y';
  case GREEN:
    return 'g';
  case BLUE:
    return 'b';
  case VIOLET:
    return 'v';
  default:
    return '\0';
  }
}
int main(int argc, char **argv) {
  // int mappings[COLOR_CYCLE][COLOR_CYCLE];

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filepath>\n", argv[0]);
    exit(1);
  }

  FILE *file_handle = fopen(argv[1], "r");
  Color from = RED;
  Color to;
  char current = '\0';
  int distance = 0;
  int maximized_distance = 0;
  int bucket[7] = {0};

  if (file_handle == NULL) {
    fprintf(stderr, "File %s couldn't be opened. Program is terminating\n",
            argv[1]);
    exit(1);
  }

  while (fscanf(file_handle, "%c", &current) != EOF) {
    to = get_color(current);
    bucket[to]++;
    if (to != SKIP) {
      // printf("%c to %c with distance: %d.\n", color_to_char(from),
      //       color_to_char(to),
      //       (6 - (from - to)) % 6 == 0 ? 6 : (6 - (from - to)) % 6);
      distance += (6 - (from - to)) % 6 == 0 ? 6 : (6 - (from - to)) % 6;
      from = to;
    }
  }

  // PART 2 MAKES THE ASSUMPTION THAT THERE IS AT LEAST ONE OF EACH COLOR
  // WHICH IS TRUE FOR THE INPUT BUT NOT SOME TESTCASES
  // calculate the maximized path
  maximized_distance += bucket[RED] * 6;
  // distance between red and violet
  maximized_distance += 5;
  maximized_distance += (bucket[VIOLET] - 1) * 6;
  // distance between violet and blue
  maximized_distance += 5;
  maximized_distance += (bucket[BLUE] - 1) * 6;
  // distane between blue and green
  maximized_distance += 5;
  maximized_distance += (bucket[GREEN] - 1) * 6;
  // distance between green and yellow
  maximized_distance += 5;
  maximized_distance += (bucket[YELLOW] - 1) * 6;
  // distance between yellow and orange
  maximized_distance += 5;
  maximized_distance += (bucket[ORANGE] - 1) * 6;

  printf("Traveled a total distance of %d.\n", distance);
  printf("The maximized travel distance is %d.\n", maximized_distance);

  fclose(file_handle);

  return 0;
}
