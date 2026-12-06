#include "main.h"
void update_maxes(int *min_max1, int *min_max2, int *min_max3, int current,
                  int count) {
  // if count is equal to zero is means it was never in the list of IDs
  if (count != 0) {
    // set the new maxes
    if (count > min_max1[MAX_COUNT_IDX]) {
      int old_max1_num = min_max1[MAX_NUM_IDX];
      int old_max1_count = min_max1[MAX_COUNT_IDX];
      min_max1[MAX_NUM_IDX] = current;
      min_max1[MAX_COUNT_IDX] = count;
      min_max3[MAX_NUM_IDX] = min_max2[MAX_NUM_IDX];
      min_max3[MAX_COUNT_IDX] = min_max2[MAX_COUNT_IDX];
      min_max2[MAX_NUM_IDX] = old_max1_num;
      min_max2[MAX_COUNT_IDX] = old_max1_count;
    } else if (count > min_max2[MAX_COUNT_IDX]) {
      min_max3[MAX_NUM_IDX] = min_max2[MAX_NUM_IDX];
      min_max3[MAX_COUNT_IDX] = min_max2[MAX_COUNT_IDX];
      min_max2[MAX_NUM_IDX] = current;
      min_max2[MAX_COUNT_IDX] = count;
    } else if (count > min_max2[MAX_COUNT_IDX]) {
      min_max3[MAX_NUM_IDX] = current;
      min_max3[MAX_COUNT_IDX] = count;
    } else {
    }
    // set the new mins
    if (count < min_max1[MIN_COUNT_IDX]) {
      int old_min1_num = min_max1[MIN_NUM_IDX];
      int old_min1_count = min_max1[MIN_COUNT_IDX];
      min_max1[MIN_NUM_IDX] = current;
      min_max1[MIN_COUNT_IDX] = count;
      min_max3[MIN_NUM_IDX] = min_max2[MIN_NUM_IDX];
      min_max3[MIN_COUNT_IDX] = min_max2[MIN_COUNT_IDX];
      min_max2[MIN_NUM_IDX] = old_min1_num;
      min_max2[MIN_COUNT_IDX] = old_min1_count;
    } else if (count < min_max2[MIN_COUNT_IDX]) {
      min_max3[MIN_NUM_IDX] = min_max2[MIN_NUM_IDX];
      min_max3[MIN_COUNT_IDX] = min_max2[MIN_COUNT_IDX];
      min_max2[MIN_NUM_IDX] = current;
      min_max2[MIN_COUNT_IDX] = count;
    } else if (count < min_max3[MIN_COUNT_IDX]) {
      min_max3[MIN_NUM_IDX] = current;
      min_max3[MIN_COUNT_IDX] = count;
    } else {
    }
  }
}

int main(int argc, char **argv) {
  // these arrays are split into two parts the max integers and the min integers
  // index 0 represents the max number itself and index 1 represents the numbers
  // count same for index 2 and 3.
  int min_max1[ARR_LEN] = {0, INT_MIN, 0, INT_MAX};
  int min_max2[ARR_LEN] = {0, INT_MIN, 0, INT_MAX};
  int min_max3[ARR_LEN] = {0, INT_MIN, 0, INT_MAX};
  // bucket that will keep the count of all the numbers
  int bucket[1000];
  memset(bucket, 0, sizeof(bucket));
  int current = 0;

  FILE *file_handle = fopen("input1.txt", "r");

  if (file_handle == NULL) {
    printf("Couldn't open input1.txt file exiting");
    exit(1);
  }

  while (fscanf(file_handle, "%d", &current) == 1) {
    // increment the bucket for each number that we read until the end of file
    bucket[current]++;
  }

  for (int i = 0; i < 1000; i++) {
    printf("Number %d with count %d\n", i, bucket[i]);
    update_maxes(min_max1, min_max2, min_max3, i, bucket[i]);
  }

  printf("Found the maxes of %d, %d, %d.\nWhich multiplied together are %d.\n",
         min_max1[MAX_NUM_IDX], min_max2[MAX_NUM_IDX], min_max3[MAX_NUM_IDX],
         min_max1[MAX_NUM_IDX] * min_max2[MAX_NUM_IDX] * min_max3[MAX_NUM_IDX]);
  printf("Found the mins of %d, %d, %d.\nWhich multiplied together are %d.\n",
         min_max1[MIN_NUM_IDX], min_max2[MIN_NUM_IDX], min_max3[MIN_NUM_IDX],
         min_max1[MIN_NUM_IDX] * min_max2[MIN_NUM_IDX] * min_max3[MIN_NUM_IDX]);

  fclose(file_handle);

  return 0;
}
