#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>


#include <unistd.h>


#include "ds_str.h"


#include "xtree_err.h"

#include "xtree_type.h"


/* All xtree text (names, values, attribute keys, input) is unsigned char *
 * so that UTF-8 survives. U() gives a string literal (or char buffer) that
 * type; the u* helpers are the unsigned char * equivalents of the string.h
 * functions the tests need. */
#define U(s)    ((const unsigned char *)(s))
#define CS(s)   ((const char *)(s))   /* for printf-style %s only */

typedef struct test_entry_t test_entry_t;

struct test_entry_t {
   xtree_type_t          *tt;
   struct xtree_errobj_t  err;
  int (*fptr) (test_entry_t *);
  size_t num;
  int lineno;
  const char *name;
  const char *input;
  const char *output;
  void *retval;    // Not sure yet what each "type_def_new" will return.

  bool selected;
};

#define ASSERT(te,cond,...)    do { \
   if (!((cond))) { \
      printf ( \
         "=======================================================\n" \
         "FAILED: %s:%d: in test %s (#%zu: line %i)\n" \
         "-------------------------------------------------------\n", \
         __FILE__, __LINE__, (te)->name, (te)->num, (te)->lineno); \
      xtree_errobj_dump (&(te)->err, NULL); \
      printf ( \
         "-------------------------------------------------------\n"); \
      printf (__VA_ARGS__); \
      printf ("\n" \
         "-------------------------------------------------------\n"); \
      xtree_type_dump ((te)->tt, stdout); \
      printf ("\n" \
         "=======================================================\n"); \
   } \
} while (0);



// There may be many different classes of test functions - this is the basic
// input -> output test. Dumped output is verified agains te->output.
int basic_io (test_entry_t *te)
{
  (void)te;
  return 0;
}


int main (int argc, char **argv)
{
  int errcount = 0;
  size_t testcount = 0;
#define BASIC_IO(_fptr,_input,_output,_retval,_errcode)  \
  { \
    .tt = NULL,             \
    .err = {},              \
    .fptr = _fptr,          \
    .num = 0,               \
    .lineno = __LINE__,     \
    .name = #_fptr,         \
    .input = _input,        \
    .output = _output,      \
    .retval = _retval,      \
                            \
    .selected = false,      \
  }

  static test_entry_t tests[] = {
    BASIC_IO (basic_io, "", "", 0, 0),
  };
#undef TEST

  static const size_t ntests = sizeof tests / sizeof tests[0];

  // Determine which tests should be selected for execution.
  for (size_t i=0; i<ntests; i++) {
    tests[i].num = i;
    if (argc == 1) {
      tests[i].selected = true;
      continue;
    }
    if (argc > 1 && (strcmp (argv[1], "all") == 0)) {
      tests[i].selected = true;
      continue;
    }
    for (int j=1; j<argc; j++) {
      if ((strcmp (argv[j], tests[i].name) == 0)) {
        tests[i].selected = true;
      } else {
      }
    }
  }

  printf ("testing tree library\n"
          "Diff this output against ./tests/outputs/tree_test.expected\n");
  for (size_t i=0; i<ntests; i++) {
    // Set up the context: initialise errobj, xtree_type_t, etc.
    ASSERT (&tests[i], !(xtree_errobj_reset (&tests[i].err, 1024)),
            "Failed to allocate error object\n");
    ASSERT (&tests[i], tests[i].tt = xtree_type_new (U(tests[i].name)),
            "Failed to create instance of xtree_type_t");

    if (tests[i].selected) {
      printf ("[%50s]: ", tests[i].name);
      fflush (stdout);
      int rc = tests[i].fptr (&tests[i]);
      printf ("%10s\n", rc ? "failed" : "passed");
      errcount += rc ? 1 : 0;
      testcount++;
    }

    // Tear down the context
    xtree_type_free (&tests[i].tt);
    xtree_errobj_reset (&tests[i].err, 0);
  }
  if (errcount) {
    printf ("FAILED: %i/%zu tests failed\n", errcount, testcount);
  } else {
    printf ("PASSED: %zu tests passed\n", testcount);
  }
  return errcount;
}
