// chester_funcs.c: Service functions for chester primarily operating
// upon suite_t structs.

#include "testing.h"

////////////////////////////////////////////////////////////////////////////////
// PROBLEM 1 Functions
////////////////////////////////////////////////////////////////////////////////

// this function will creating the testing directory specified in the given
// suite_t struct, but make sure there is no file with the testdir name
int suite_create_testdir(suite_t *suite) {
  // create a stat struct to inspect the current directory
  struct stat sb;
  // use the stat function call to get information about testdir if it exists
  if (stat(suite->testdir, &sb) != -1) {
    // if testdir exists, the file type is checked to see if it is a director
    // or no, in which it will return a error if it is not
    if (S_ISDIR(sb.st_mode)) {
      return 0;
    } else {
      printf(
          "ERROR: Could not create test directory '%s'\n       Non-directory "
          "file with that name already exists\n",
          suite->testdir);
      return -1;
    }
  }

  // if the file doesn't exist then the directory is created with
  // user read, write, and execute permissions
  mkdir(suite->testdir, S_IRUSR | S_IWUSR | S_IXUSR);
  return 1;
}
// PROBLEM 1: Creates the testing results directory according to the
// name in the suite `testdir` field. If testdir does not exist, it is
// created as directory with permisions of User=read/write/execute
// then returns 1. If testdir already exists and is a directory, does
// nothing and returns 0. If a non-directory file named testdir
// already exists, print an error message and return -1 to indicate
// testing cannot proceed. The error message is:
//
// ERROR: Could not create test directory 'XXX'
//        Non-directory file with that name already exists
//
// with XXX substituted with the value of testdir
//
// CONSTRAINT: This function must be implemented using low-level
// system calls. Use of high-level calls like system("cmd") will be
// reduced to 0 credit. Review system calls like stat() and mkdir()
// for use here. The access() system call may be used but keep in mind
// it does not distinguish between regular files and directories.

// This function wll use sprintf to create the properly formated outfile
// and then set the suite->tests[testnum] outfile_name field to that one
int suite_test_set_outfile_name(suite_t *suite, int testnum) {
  if (testnum >= 0 && testnum < MAX_TESTS) {
    // buf is a container that will be used with sprintf to construct
    // the file name
    char buf[100];
    // using sprintf to put the properly formated string into bug
    sprintf(buf, "%s/%s-output-%02d.txt", suite->testdir, suite->prefix,
            testnum);
    // then use strdup to heap allocate buf, and set it as the outfile_name
    // field
    suite->tests[testnum].outfile_name = strdup(buf);
  }
  return 0;
}
// PROBLEM 1: Sets the field `outfile_name` for the numbered
// tests. The filename is constructed according to the pattern
//
// TESTDIR/PREFIX-output-05.txt
//
// with TESTDIR and PREFIX replaced by the testdir and prefix fields
// in the suite and the 05 replaced by the test number. The test
// number is formatted as indicated: printed in a width of 2 with 0
// padding for single-digit test numbers. The sprintf() or snprintf()
// functions are useful to create the string. The string is then
// duplicated into the heap via strdup() and a pointer to it saved in
// `outfile_name`. The file is not created but the name will be used
// when starting a test as output will be redirected into
// outfile_name. This function should always return 0.

// create the infile_name if there is input required. Uses sprintf to create
// the file name, then mallocs to the infile_name field, and opens the file,
// and copies whats in input into the file, and closes it then returns
int suite_test_create_infile(suite_t *suite, int testnum) {
  // checks that there is input required for this test
  if (suite->tests[testnum].input != NULL) {
    // used to store the file name that will be created using sprintf()
    char file_name[256];
    sprintf(file_name, "%s/%s-input-%02d.txt", suite->testdir, suite->prefix,
            testnum);
    // use strdup to malloc the file_name string into the infile_name field
    suite->tests[testnum].infile_name = strdup(file_name);

    // opens the file_name, with read, write, create, and trunicate if the file
    // exists. Also sets the user permissions to read and write
    int fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

    // error checking to make sure the file was correctly opened
    if (fd == -1) {
      perror("Could not create input file");
      return -1;
    }

    // uses write to put the string in field input into the file
    write(fd, suite->tests[testnum].input, strlen(suite->tests[testnum].input));
    // close the file
    close(fd);
  }

  return 0;
}
// PROBLEM 1: Creates a file that is used as input for the numbered
// test. The file will contain the contents of the `input` field. If
// that field is NULL, this function immediately returns. Otherwise, a
// file named like
//
//   TESTDIR/PREFIX-input-05.txt
//
// is created with TESTDIR and PREFIX replaced by the `testdir` field
// and `prefix` fields of the suite and the 05 replaced by the test
// number. A copy of this filename is duplicated and retained in the
// `infile_name` field for the test. After opening this file, the
// contents of the `input` field are then written to this file before
// closing the file and returning
// 0. The testing directory is assumed to exist by this function. The
// options associated with the file are to be the following:
// - Open write only
// - Create the file if it does not exist
// - Truncate the file if it does exist
// - Created files have the User Read/Write permission set
// If the function cannot create the input file due to open() failing,
// an error message is printed and -1 is returned; the error message is
// printed using perror() and will appear as:
//
//   Could not create input file : CAUSE
//
// with the portion to the right being added by perror() to show the
// system cause

// function used to read the actual ouput that is expected for the test. ]
// Stat is used to determine the size of the file, and then read() is used to
// get the input, and set the output_actual field
int suite_test_read_output_actual(suite_t *suite, int testnum) {
  // open the expected output file name, in read only mode
  int fd = open(suite->tests[testnum].outfile_name, O_RDONLY);
  // error handling in case there is a issues opening the file
  if (fd == -1) {
    perror("Couldn't open file");
    return fd;
  }

  // creating the stat struct that will be used to to get file info
  struct stat sb;
  stat(suite->tests[testnum].outfile_name, &sb);
  // get the size of the file in bytes from the stat struct
  int size = (int)sb.st_size;
  // create a string buffer that will be used to store the output
  char buf[size + 1];
  // read in the output expected, and will read size number of bytes
  int bytes_read = read(fd, buf, size);
  // error handling if there was a issue reading the file
  if (bytes_read == -1) {
    perror("Couldn't open file");
    return bytes_read;
  }
  // make sure that the string read is null terminated
  buf[bytes_read] = '\0';
  // also make sure that there isn't already a heap allocated string present
  // in the test output_actual field
  free(suite->tests[testnum].output_actual);
  // then use strdup to heap allocate the string read from the file
  suite->tests[testnum].output_actual = strdup(buf);
  // close the file that was open
  close(fd);

  return bytes_read;
}
// PROBLEM 1: Reads the contents of the file named in field
// `outfile_name` for the given testnum into heap-allocated space and
// assigns the output_actual field to that space. Uses a combination
// of stat() and read() to efficiently read in the entire contents of
// a file into a malloc()'d block of memory, null terminates it (\0)
// so that the contents may treatd as a valid C string. Returns the
// total number of bytes read from the file on on success (this is
// also the length of the `output_actual` string). If the file could
// not be opened or read, the `output_actual` field is not changed and
// -1 is returned.
//
// CONSTRAINT: This function should perform at most 1 heap allocation;
// use of the realloc() function is barred. System calls like stat()
// MUST be used to determine the amount of memory needed before
// allocation, Failure to do so will lead to loss of credit.

////////////////////////////////////////////////////////////////////////////////
// PROBLEM 2 Functions
////////////////////////////////////////////////////////////////////////////////
//
// PROBLEM 2: Start a child process that will run program in the
// indicated test number. The parent process first sets the
// outfile_name and creates infile_name with the program input. It
// then creates a child process, sets the test field `child_pid` to
// the child process ID and returns 0.
//
// The child sets up output redirection so that the standard out AND
// standard error streams for the child process is channeled into the
// file named in field `outfile_name`. Note that standard out and
// standard error are "merged" so that they both go to the same
// `outfile_name`. This file should have the same options used when
// opening it as described in suite_test_create_infile(). If
// infile_name is non-NULL, input redirection is also set up with
// input coming from the file named in field `infile_name`. Uses the
// split_into_argv() function to create an argv[] array which is
// passed to an exec()-family system call.
//
// Any errors in the child during input redirection setup, output
// redirection setup, or exec()'ing print error messages and cause an
// immediate exit() with an associated error code. These are as
// follows:
//
// | CONDITION            | EXIT WITH CODE         | |
// |----------------------+------------------------+---------------------------------------------|
// | Input redirect fail  | exit(TESTFAIL_INPUT);  | | | Output redirect fail
// | exit(TESTFAIL_OUTPUT); |                                             | |
// Exec failure         | exit(TESTFAIL_EXEC);   | Prints 'ERROR: test program
// failed to exec' |
//
// Since output redirection is being set up, printing error messages
// in the child process becomes unreliable. Instead, the exit_code for
// the child process should be checked for one of the above values to
// determine what happened.
//
// NOTE: When correctly implemented, this function should never return
// in the child process though the compiler may require a `return ??`
// at the end to match the int return type. NOT returning from this
// function in the child is important as if a child manages to return,
// there will now be two instances of chester running with the child
// starting its own series of tests which will not end well...

// Function that will start running a test by creating a child process that will
// then take the input parameters and exec into the program that needs to be run
int suite_test_start(suite_t *suite, int testnum) {
  // sets up the outfile_name making sure it is initialized
  suite_test_set_outfile_name(suite, testnum);
  // makes sure that if a infile is needed it is also initialized
  suite_test_create_infile(suite, testnum);

  // fork a child process, pid is non zero in parent and 0 in child
  pid_t child_pid = fork();
  if (child_pid == 0) {
    // opens the outfile with write, create, and truncate permissions
    int retval;
    int fd = open(suite->tests[testnum].outfile_name,
                  O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    // there was a error opening the file
    if (fd == -1) {
      exit(TESTFAIL_OUTPUT);
    }
    // make outfile_name where standard out fd points to
    retval = dup2(fd, STDOUT_FILENO);
    // there was a error with dup
    if (retval == -1) {
      exit(TESTFAIL_OUTPUT);
    }

    // make outfile_name where standard error fd points to
    retval = dup2(fd, STDERR_FILENO);
    // there was an error with dup
    if (retval == -1) {
      exit(TESTFAIL_OUTPUT);
    }
    // close the outfile
    close(fd);

    // check if infile_name is non-null
    if (suite->tests[testnum].infile_name != NULL &&
        suite->tests[testnum].infile_name[0] != '\0') {

      // opens the file in readonly permission is there is input
      fd = open(suite->tests[testnum].infile_name, O_RDONLY);
      // this means there was a error opening the infile
      if (fd == -1) {
        exit(TESTFAIL_INPUT);
      }
      // redirect STDIN to the infile
      retval = dup2(fd, STDIN_FILENO);
      // there was a error using dup to redirect input
      if (retval == -1) {
        exit(TESTFAIL_INPUT);
      }
      // close the file
      close(fd);
    }

    // prepare to call exec with the current child by creating its argv arr
    char *child_argv[32];
    for (int i = 0; i < 32; i++) {
      child_argv[i] = NULL;
    }
    int argc_ptr;
    // use the helper function split_into_argv to create child argv
    retval =
        split_into_argv(suite->tests[testnum].program, child_argv, &argc_ptr);
    // there was a error in creating the argv array
    if (retval == 1) {
      exit(TESTFAIL_EXEC);
    }

    // exec into the program specified in the test with its created argv
    execvp(suite->tests[testnum].program, child_argv);

    // should never get here is the exec works properly, but if it doesn't
    // then this will return the exit code
    perror("ERROR: test program failed to exec");
    exit(TESTFAIL_EXEC);
    return TESTFAIL_EXEC;
  } else {
    // parent process will set the child_pid for the test and change the state
    // to TEST_RUNNING
    suite->tests[testnum].child_pid = child_pid;
    suite->tests[testnum].state = TEST_RUNNING;
    // waiting for the child to complete to extract exit status
  }

  return 0;
}
////////////////////////////////////////////////////////////////////////////////
// PROBLEM 2 Functions
////////////////////////////////////////////////////////////////////////////////
//
// PROBLEM 2: Start a child process that will run program in the
// indicated test number. The parent process first sets the
// outfile_name and creates infile_name with the program input. It
// then creates a child process, sets the test field `child_pid` to
// the child process ID and returns 0.
//
// The child sets up output redirection so that the standard out AND
// standard error streams for the child process is channeled into the
// file named in field `outfile_name`. Note that standard out and
// standard error are "merged" so that they both go to the same
// `outfile_name`. This file should have the same options used when
// opening it as described in suite_test_create_infile(). If
// infile_name is non-NULL, input redirection is also set up with
// input coming from the file named in field `infile_name`. Uses the
// split_into_argv() function to create an argv[] array which is
// passed to an exec()-family system call.
//
// Any errors in the child during input redirection setup, output
// redirection setup, or exec()'ing print error messages and cause an
// immediate exit() with an associated error code. These are as
// follows:
//
// | CONDITION            | EXIT WITH CODE         | |
// |----------------------+------------------------+---------------------------------------------|
// | Input redirect fail  | exit(TESTFAIL_INPUT);  | | | Output redirect fail
// | exit(TESTFAIL_OUTPUT); |                                             | |
// Exec failure         | exit(TESTFAIL_EXEC);   | Prints 'ERROR: test program
// failed to exec' |
//
// Since output redirection is being set up, printing error messages
// in the child process becomes unreliable. Instead, the exit_code for
// the child process should be checked for one of the above values to
// determine what happened.
//
// NOTE: When correctly implemented, this function should never return
// in the child process though the compiler may require a `return ??`
// at the end to match the int return type. NOT returning from this
// function in the child is important as if a child manages to return,
// there will now be two instances of chester running with the child
// starting its own series of tests which will not end well...

// gets the status of the child process in testnum, and checks if it
// successfully terminated or not, and then sets the status of the test field
// state
int suite_test_finish(suite_t *suite, int testnum, int status) {
  // checks if there was a signal, like a segmentation fault or something
  // similart
  if (WIFSIGNALED(status)) {
    suite->tests[testnum].exit_code_actual = -(WTERMSIG(status));
  } else {
    // if there was no signal get the exit code like normal
    suite->tests[testnum].exit_code_actual = WEXITSTATUS(status);
  }
  if (status < 0) {
    perror("There was an abnormal exit from child");
    return -1;
  }
  if (status == TESTFAIL_INPUT) {
    perror("There was an issue with input in child");
  }
  if (status == TESTFAIL_OUTPUT) {
    perror("There was an issue with output in child");
  }
  if (status == TESTFAIL_EXEC) {
    perror("There was an issue with exec call in child");
  }
  // get the output that was created from the test
  suite_test_read_output_actual(suite, testnum);
  int exit_flag = 1;
  int output_flag = 1;

  // check if the expected and actual output match
  if (suite->tests[testnum].output_expect != NULL) {
    if (strcmp(suite->tests[testnum].output_expect,
               suite->tests[testnum].output_actual) != 0) {
      output_flag = 0;
    }
  }

  // check if the expected and actual return code match
  if (suite->tests[testnum].exit_code_expect !=
      suite->tests[testnum].exit_code_actual) {
    exit_flag = 0;
  }

  // if the output and return code match then the test passed otherwise,
  // the test failed
  if (exit_flag && output_flag) {
    suite->tests[testnum].state = TEST_PASSED;
    suite->tests_passed++;
  } else {
    suite->tests[testnum].state = TEST_FAILED;
  }

  return 0;
}
// PROBLEM 2
//
// Processes a tests after its child process has completed and
// determines whether the tests passes / fails.
//
// The `status` parameter comes from a wait()-style call and is use to
// set the `exit_code_actual` of the test. `exit_code_actual` is one
// of the following two possibilities:
// - 0 or positive integer: test program exited normally and the exit
//   code/status is stored.
// - Negative integer: The tested program exited abnormally due to
//   being signaled and the negative of the signal number is
//   stored. Ex: child received SIGSEGV=11 so exit_code_actual is -11.
// If `status` indicated neither a normal nor abnormal exit, this
// function prints an error and returns (this case is not tested).
//
// Output produced by the test is read into the `output_actual` field
// using previously written functions.
//
// The test's `state` field is set to one of TEST_PASSED or
// TEST_FAILED. Comparisons are done between the fields:
// - output_expect vs output_actual (strings)
// - exit_code_expect vs exit_code_actual (int)
//
// If there is a mismatch with these, the test has failed and its
// `state` is set to TEST_FAILED. If both sets of fields match, the
// state of the test becomes `TEST_PASSED` and the suite's
// `tests_passed` field is incremented.
//
// Special Case: if output_expect is NULL, there is no expected output
// and comparison to output_actual should be skipped. This covers
// testing cases where a program is being run to examine only whether
// it returns the correct exit code or avoids segfaults.

////////////////////////////////////////////////////////////////////////////////
// PROBLEM 3 Functions
////////////////////////////////////////////////////////////////////////////////

// Will print the window on str, specified by the center, and lrwidth parameters
void print_window(FILE *out, char *str, int center, int lrwidth) {
  int start = center - lrwidth;
  int end = center + lrwidth;
  // check that the start is not less than 0
  if (start < 0) {
    start = 0;
  }
  // check that the end is not greater than the length of the string
  if (end >= strlen(str)) {
    end = strlen(str) - 1;
  }

  // then loop from the start at the character, and print each character until
  // end is reached, and then return =
  for (int i = start; i <= end; i++) {
    fprintf(out, "%c", str[i]);
  }
  fprintf(out, "\n");
}
// PROBLEM 3
//
// Print part of the string that contains index center to the given
// out file. Print characters in the string between
// [center-lrwidth,center+lrwidth] with the upper bound being
// inclusive. If either the start or stop point is out of bounds,
// truncate the printing: the minimum starting point is index 0, the
// maximum stopping point is the string length.
//
// EXAMPLES:
// char *s = "ABCDEFGHIJKL";
// //         012345678901
// print_window(stdout, s, 4, 3);
// // BCDEFGH
// // 1234567
// print_window(stdout, s, 2, 5);
// // ABCDEFGH
// // 01234567
// print_window(stdout, s, 8, 4);
// // EFGHIJKL
// // 45678901
//
// NOTE: this function is used when creating test results to show
// where expected and actual output differ

// compares to strings and finds where there lengths are different and then
// returns that location. If the strings are completely the same then -1 is
// returned. And if one string is longer than the other, and they are identical
// the length of the smaller string is returned
int differing_index(char *strA, char *strB) {
  // case where the length of the strings are the same
  if (strlen(strA) == strlen(strB)) {
    // loop through and compare the strings character by character for
    // differences
    for (int i = 0; i < strlen(strB); i++) {
      // return the current index i if the characters at index are not equal
      if (strA[i] != strB[i]) {
        return i;
      }
    }

    // return -1 to indicate they are equal
    return -1;
  } else if (strlen(strA) > strlen(strB)) {
    // case where length of strA is greater than strB
    // loop through character by character and find differences
    for (int i = 0; i < strlen(strB); i++) {
      // return current index because is difference in characters was found
      if (strA[i] != strB[i]) {
        return i;
      }
    }

    // if no difference was found return length of smaller string which is strB
    return strlen(strB);
  } else {
    // final case is that strA is smaller than strB
    // still loop through character by character to locatate differences
    for (int i = 0; i < strlen(strA); i++) {
      // return current index because a difference in characters was found
      if (strA[i] != strB[i]) {
        return i;
      }
    }

    // if no differences in characters are found then this function will return
    // smaller string strA in this case
    return strlen(strA);
  }
}
// PROBLEM 3
//
// Finds the lowest index where different characters appear in strA and
// strB. If the strings are identical except that one is longer than
// the other, the index returned is the length of the shorter
// string. If the strings are identical, returns -1.
//
// EXAMPLES:
// differing_index("01234567","0123x567") -> 4
// differing_index("012345","01234567")   -> 6
// differing_index("012345","01x34567")   -> 2
// differing_index("012345","012345")     -> -1
//
// NOTE: this function is used when creating test results to show
// where expected and actual output differ

int suite_test_make_resultfile(suite_t *suite, int testnum) {
  // constants used to display passing or failing a test
  const char *FAIL = "FAIL";
  const char *OK = "ok";
  char buf[256];
  // creating the results file that will be used
  sprintf(buf, "%s/%s-result-%02d.md", suite->testdir, suite->prefix, testnum);
  FILE *fh = fopen(buf, "w");
  // this indicates there was a error opening up the results file
  if (fh == NULL) {
    printf("ERROR: Could not create result file '%s'\n", buf);
    return -1;
  }
  // add the results file name to the test using strdup
  suite->tests[testnum].resultfile_name = strdup(buf);

  // creating the testnum and title
  fprintf(fh, "# TEST %d: %s (%s)\n", testnum, suite->tests[testnum].title,
          suite->tests[testnum].state == TEST_PASSED ? OK : FAIL);
  // writing the testnum and title to the file

  // create the string for the description for the output file
  fprintf(fh, "## DESCRIPTION\n%s", suite->tests[testnum].description);

  // create the string for the program that is being run
  fprintf(fh, "## PROGRAM: %s\n\n", suite->tests[testnum].program);

  // checking if there is input or not
  if (suite->tests[testnum].input != NULL) {
    fprintf(fh, "## INPUT:\n%s", suite->tests[testnum].input);
  } else {
    // alternative printing if there is no input
    fprintf(fh, "## INPUT: None\n");
  }

  // checking if there is a expected output or not
  if (suite->tests[testnum].output_expect == NULL) {
    fprintf(fh, "## OUTPUT: skipped check\n\n");
  } else {
    int index = differing_index(suite->tests[testnum].output_expect,
                                suite->tests[testnum].output_actual);
    // checks where the output matches (-1) or not
    if (index == -1) {
      // printing if the output matches
      fprintf(fh, "## OUTPUT: ok\n");
    } else {
      // this is the printing if the output doesn't match
      fprintf(fh, "## OUTPUT: MISMATCH at char position %d\n", index);
      fprintf(fh, "### Expect\n");
      print_window(fh, suite->tests[testnum].output_expect, index,
                   TEST_DIFFWIDTH);
      fprintf(fh, "### Actual\n");
      print_window(fh, suite->tests[testnum].output_actual, index,
                   TEST_DIFFWIDTH);
      fprintf(fh, "\n");
    }
  }

  // checking if the exit codes match or not
  if (suite->tests[testnum].exit_code_expect ==
      suite->tests[testnum].exit_code_actual) {
    // printing if the exit codes match
    fprintf(fh, "## EXIT CODE: ok\n\n");
  } else {
    // if the exit codes don't match then the difference codes are printed
    fprintf(fh, "## EXIT CODE: MISMATCH\n");
    fprintf(fh, "- Expect: %d\n", suite->tests[testnum].exit_code_expect);
    fprintf(fh, "- Actual: %d\n\n", suite->tests[testnum].exit_code_actual);
  }

  // prints the result of the test ok/fail
  fprintf(fh, "## RESULT: %s\n",
          suite->tests[testnum].state == TEST_PASSED ? OK : FAIL);
  // close the file
  fclose(fh);
  return 0;
}
// PROBLEM 3
//
// Creates a result file for the given test. The general format is shown in
// the example below.
//   # TEST 6: wc 1 to 10 (FAIL)              // testnum and test title, print
//   "ok" for passed tests
//   ## DESCRIPTION
//   Checks that wc works with input          // description field of test
//
//   ## PROGRAM: wc                           // program field of test
//
//   ## INPUT:                                // input field of test, "INPUT:
//   None" for NULL input
//   1
//   2
//   3
//   4
//   5
//   6
//   7
//   8
//   9
//   10
//                                            // if output_expect is NULL,
//                                            print "OUTPUT: skipped check"
//   ## OUTPUT: MISMATCH at char position 3   // results of differing_index()
//   between
//   ### Expect                               // output_expect and
//   output_actual fields 10 10 21                                 //
//   output_expect via calls to print_window()
//
//   ### Actual
//   10  9 20                                 // output_actual via calls to
//   print_window()
//                                            // if no MISMATCH in output,
//                                            prints ## OUTPUT: ok
//
//   ## EXIT CODE: ok                         // MISMATCH if exit_code_expect
//   and actual don't match and
//                                            // prints Expect/Actual values
//   ## RESULT: FAIL                          // "ok" for passed tests
//
// The file to create is named according to the pattern
//
// TESTDIR/PREFIX-result-05.md
//
// with TESTDIR / PREFIX and 05 substituted for the `testdir` and
// `prefix` fields of suite and 05 for the testnum (width 2 and
// 0-padded). Note the use of the .md extension to identify the output
// as Markdown formatted text.
//
// The output file starts with a heading which prints the a heading
// with the testnum and title in it along with ok/FAIL based on the
// `state` of the test. Then 6 sections are printed which are
// 1. DESCRIPTION
// 2. PROGRAM
// 3. INPUT
// 4. OUTPUT (comparing output_expect and output_actual)
// 5. EXIT CODE (comparing exit_code_expect and exit_code_actual)
// 6. RESULT
//
// In the OUTPUT section, if a difference is detected at position N
// via the differing_index() function, then a window around position N
// is printed into the file for both the expected and actual
// output. The window width used is defined in the header via the
// constant TEST_DIFFWIDTH and is passed to print_window() function.
//
// If the output_expect field is NULL, the OUTPUT section header has
// the message "skipped check" printed next to it.
//
// In the EXIT CODE section, if there is a mismatch between the
// expected and actual exit_code, then they are both printed as in:
// ## EXIT CODE: MISMATCH
// - Expect: 0
// - Actual: 1
//
// The final RESULT section prints either ok / FAIL depending on the
// test state.
//
// If the result file cannot be opened/created, this file prints the
// error message
//   ERROR: Could not create result file 'XXX'
// with XXX substituted for the file name and returns -1. Otherwise
// the function returns 0 on successfully creating the resultfile.

////////////////////////////////////////////////////////////////////////////////
// PROBLEM 4 Functions
////////////////////////////////////////////////////////////////////////////////

int suite_run_tests_singleproc(suite_t *suite) {
  // creating the testing directory
  int ret = suite_create_testdir(suite);
  // checking that the directory was able to be created successfully
  if (ret == -1) {
    printf("ERROR: Failed to create test directory\n");
    return ret;
  }

  // printing that the tests are being run
  printf("Running with single process: ");
  // loop through all the tests that need to be run
  for (int i = 0; i < suite->tests_torun_count; i++) {
    ret = suite_test_start(suite, suite->tests_torun[i]);
    // check the return value of the tests being run
    if (ret < 0) {
      printf("There was an error starting the test");
    }
    int status;
    // wait for the current child process to complete
    wait(&status);
    // then extract the return value from the child, and set the state
    ret = suite_test_finish(suite, suite->tests_torun[i], status);
    // check if the process was successfully able to finish
    if (ret < 0) {
      printf("There was an error reading the status");
    }
    ret = suite_test_read_output_actual(suite, suite->tests_torun[i]);
    // check if the output was able to be read correctly
    if (ret < 0) {
      printf("There was an error reading the actual output");
    }
    ret = suite_test_make_resultfile(suite, suite->tests_torun[i]);
    // check if the results file was able to be made correctly
    if (ret < 0) {
      printf("There was an error creating the results file");
    }

    printf(".");
  }
  printf(" Done\n");
  return 0;
}
// PROBLEM 4
//
// Runs tests in the suite one at time. Before begining the tests,
// creates the testing directory with a call to
// suite_create_testdir().  If the directory cannot be created, this
// function returns -1 without further action.
//
// The tests with indices in the field `tests_torun[]` are run in the
// order that they appear there. This is done in a loop.
// `suite_test_start(..)` is used to start tests and wait()-style
// system calls are used to suspend execution until the child process
// is finished. Additional functions previously written are then used
// to
// - Assign the exit_code for the child
// - Read the actual output into the test struct
// - Set the pass/fail state
// - Produce a results file for the test
//
// Prints the "Running with single process:" and each test that
// completes prints a "." on the screen to give an indication of
// progress. "Done" is printed when all tests complete so that a full
// line which runs 8 tests looks like
//
//    Running with single process: ........ Done
//
// If errors arise such as with waiting for a child process, failures
// with getting the test output, or other items, error messages should
// be printed but the loop should continue. No specific error messages
// are required and no testing is done; error messages are solely to
// aid with debugging problems.

void suite_print_results_table(suite_t *suite) {
  // loop through all of the tests that need to be complete
  for (int i = 0; i < suite->tests_torun_count; i++) {
    // get the testnumber that needs to be run
    int testnum = suite->tests_torun[i];
    // printing with the format specifiers required for the spacing
    printf("%2d) %-20s : ", testnum, suite->tests[testnum].title);
    // check if the test passed or not to determine the correct printing
    if (suite->tests[testnum].state == TEST_PASSED) {
      printf("ok\n");
    } else {
      printf("FAIL -> see %s/%s-result-%02d.md\n", suite->testdir,
             suite->prefix, testnum);
    }
  }
}
// PROBLEM 4
//
// Prints a table of test results formatted like the following.
//
//  0) echo check           : FAIL -> see chester-test/prob1-result-00.txt
//  1) sleep 2s             : ok
//  2) pwd check            : FAIL -> see chester-test/prob1-result-02.txt
//  3) seq check            : ok
//  4) ls check             : FAIL -> see chester-test/prob1-result-04.txt
//  5) ls not there         : ok
//  6) wc 1 to 10           : FAIL -> see chester-test/prob1-result-06.txt
//  7) date runs            : ok
//
// The test number at the beginning of the line is printed with width
// 2 and space padded. The Test title is printed with a width of 20,
// left-aligned using capabilities of printf().  If the test passes,
// the message "ok" is added while if it fails, a FAIL appears and the
// result file associated with the test is indicated. This function
// honors the `tests_torun[]` array and will only print table results
// for tests with indices in this array.

////////////////////////////////////////////////////////////////////////////////
// PROBLEM 5 Functions
////////////////////////////////////////////////////////////////////////////////

int main(int argc, char *argv[]);
// PROBLEM 5
//
// Defined in the file chester_main.c. Entry point for the Chester
// application which may be invoked with one of the following command
// line forms along with expected output.
//
// >> ./chester tests.md        # RUNS ALL TESTS
// tests.md : running 8 / 8 tests
// Running with single process: ........ Done
//  0) echo check           : FAIL -> see chester-test/prob1-result-00.txt
//  1) sleep 2s             : ok
//  2) pwd check            : FAIL -> see chester-test/prob1-result-02.txt
//  3) seq check            : ok
//  4) ls check             : FAIL -> see chester-test/prob1-result-04.txt
//  5) ls not there         : ok
//  6) wc 1 to 10           : FAIL -> see chester-test/prob1-result-06.txt
//  7) date runs            : ok
// Overall: 4 / 8 tests passed
//
// >> ./chester tests.md 2 4 6  # RUNS ONLY 3 TESTS NUMBERED 2 4 6
// tests.md : running 3 / 8 tests
// Running with single process: ... Done
//  2) pwd check            : FAIL -> see chester-test/prob1-result-02.txt
//  4) ls check             : FAIL -> see chester-test/prob1-result-04.txt
//  6) wc 1 to 10           : FAIL -> see chester-test/prob1-result-06.txt
// Overall: 0 / 3 tests passed
//
// main() parses the indicated input file to create a test suite
// struct. It then determines if all tests or only specified tests
// will be run by analyzing the command line argument structure. The
// `suite.tests_torun[]` and `suite.test_torun_count` fields are set
// according to which tests will be run: either specified tests only
// or 0..tests_count-1 for all tests.
//
// Before running tests, output lines are printed indicating the test
// file and number of tests to be run versus the total number of tests
// in the file. The tests are then run and an output table is produced
// using appropriate functions. The "Overall" line is printed with the
// count of tests passed and that were actually run.
//
// MAKEUP CREDIT: Support the following additional invocations that
// support concurrent test execution.
//
// >> ./chester -max_procs 4 tests.md         # RUN ALL TESTS WITH
// tests.md : running 8 / 8 tests             # 4 CONCURRENT PROCESSES
// Running with 4 processes: ........ Done
//  0) echo check           : FAIL -> see chester-test/prob1-result-00.txt
//  1) sleep 2s             : ok
//  2) pwd check            : FAIL -> see chester-test/prob1-result-02.txt
//  3) seq check            : ok
//  4) ls check             : FAIL -> see chester-test/prob1-result-04.txt
//  5) ls not there         : ok
//  6) wc 1 to 10           : FAIL -> see chester-test/prob1-result-06.txt
//  7) date runs            : ok
// Overall: 4 / 8 tests passed
//
// >> ./chester -max_procs 3 tests.md 2 4 6   # RUN 3 SELECTED TESTS WITH
// tests.md : running 3 / 8 tests             # 3 CONCURRENT PROCESSES
// Running with 3 processes: ... Done
//  2) pwd check            : FAIL -> see chester-test/prob1-result-02.txt
//  4) ls check             : FAIL -> see chester-test/prob1-result-04.txt
//  6) wc 1 to 10           : FAIL -> see chester-test/prob1-result-06.txt
// Overall: 0 / 3 tests passed
//
// Concurrently running processes are run via the associated
// `suite_run_tests_multiproc()` program.  The `-max_procs` command
// line flag sets the `suite.max_procs` field which is used in
// `suite_run_tests_multiproc()` to launch multiple processes to speed
// up test completion.

int suite_testnum_with_pid(suite_t *suite, pid_t pid);
// MAKEUP CREDIT: Finds the test that has child_pid equal to pid and
// returns that its index. If no test with the pid given is found,
// returns -1. This function is used during
// suite_run_tests_singleproc() to look up the test associated with a
// completed child process.

int suite_run_tests_multiproc(suite_t *suite) {
  printf("Running with %d processes: ", suite->max_procs);
  suite_create_testdir(suite);
  int tests_count = suite->tests_torun_count;
  int tests_index = 0;
  int tests_complete = 0;
  int proc_max = suite->max_procs;
  int procs_running = 0;
  while (tests_complete < tests_count) {
    if (procs_running < proc_max && tests_index < tests_count) {
      suite_test_start(suite, suite->tests_torun[tests_index]);
      tests_index++;
      procs_running++;
    } else {
      int ret = 0;
      int status = 0;
      // wait for the current child process to complete
      pid_t child = wait(&status);
      int testnum = 0;
      for (int i = 0; i < suite->tests_torun_count; i++) {
        testnum = suite->tests_torun[i];
        if (child == suite->tests[testnum].child_pid) {
          break;
        }
      }
      // then extract the return value from the child, and set the state
      suite_test_finish(suite, testnum, status);

      tests_complete++;
      procs_running--;
      ret = suite_test_read_output_actual(suite, testnum);
      // check if the output was able to be read correctly
      if (ret < 0) {
        printf("There was an error reading the actual output");
        return -1;
      }
      ret = suite_test_make_resultfile(suite, testnum);
      // check if the results file was able to be made correctly
      if (ret < 0) {
        printf("There was an error creating the results file");
        return -1;
      }

      printf(".");
    }
  }
  printf(" Done\n");
  return 0;
}
// MAKEUP CREDIT: Like suite_run_tests_singleproc() but uses up to
// suite.max_procs concurrent processes to do so. This will speed up
// tests if multiple processors are available or if tests are bounded
// by I/O operations. The general algorithm to achieve concurrent
// execution is described in the project description and should be
// consulted carefully when implementing this function.
