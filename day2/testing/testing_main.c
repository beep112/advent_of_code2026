#include "testing.h"

// main function that will read in the testing file, and specific tests to run
// if given. Then it will run those tests, display the ones that passed
// or didn't and where to look for testing results, and then display the
// overall pass rate
int main(int argc, char *argv[]) {
  int max_procs = 0;
  int arg_offset = 1;
  char *infilename;
  suite_t suite;
  int ret;

  // Check for insufficient arguments
  if (argc < 2) {
    printf("ERROR: No input file provided\n");
    return 1;
  }

  // Check for -max_procs option
  if (argc >= 4 && strcmp(argv[1], "-max_procs") == 0) {
    max_procs = atoi(argv[2]);
    arg_offset = 3; // skip over -max_procs and its value
  }

  // Get input filename
  infilename = argv[arg_offset];
  // Initialize suite
  suite_init(&suite);
  // set the max_procs field
  suite.max_procs = max_procs;
  // Create suite from file
  ret = suite_init_from_file_peg(&suite, infilename);
  if (ret == -1) {
    printf("ERROR: Unable to initialize chester\n");
    return 1;
  }

  // Handle test selection
  printf("%d\n", argc);
  if (argc == arg_offset + 1) {
    // No specific tests specified, run all tests
    suite.tests_torun_count = suite.tests_count;
    for (int i = 0; i < suite.tests_count; i++) {
      suite.tests_torun[i] = i;
    }
  } else {
    // Specific tests specified
    suite.tests_torun_count = argc - (arg_offset + 1);
    for (int i = arg_offset + 1; i < argc; i++) {
      suite.tests_torun[i - (arg_offset + 1)] = atoi(argv[i]);
    }
  }

  // Print initial message
  printf("%s : running %d / %d tests\n", infilename, suite.tests_torun_count,
         suite.tests_count);

  // Run tests based on max_procs setting
  if (max_procs > 0) {
    ret = suite_run_tests_multiproc(&suite);
  } else {
    ret = suite_run_tests_singleproc(&suite);
  }

  // Handle test run errors
  if (ret < 0) {
    suite_dealloc(&suite);
    return 1;
  }

  // Print results
  suite_print_results_table(&suite);
  printf("Overall: %d / %d tests passed\n", suite.tests_passed,
         suite.tests_torun_count);

  // Clean up and exit
  suite_dealloc(&suite);
  return 0;
}
