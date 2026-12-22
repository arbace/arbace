/* ci-run verdict: exit 0. The library builtins' prototypes (queue 870, after-tag 202; gcc 15.2's builtins.def and
   builtin-types.def): strnlen's and fwrite's result is size_t, index, rindex, stpcpy, strdup, strndup and mempcpy give
   pointers, atol, strtol and imaxabs a long, and an argument is converted to the parameter's type. ci's checker typed each as an
   int function of no prototype: the comparisons below were signed, *__builtin_index a check error. atol and strtol are no
   builtins of gcc 15.2's (builtins.def has neither), so they are not here. gcc 15.2's run is owed to the oracle tier
   (bin/ci record-ref --corpus ci-run --only builtin-lib-types.c). */
#include <stdio.h>
#include <string.h>

static int bad;
#define OK(c) do { if (!(c)) { bad++; printf ("line %d: %s\n", __LINE__, #c); } } while (0)

int
main (void)
{
  char b[16] = "abcabc", c[16];
  volatile double nine = 9.5, three = 3.9;
  volatile long big = -5000000000;
  OK (__builtin_strnlen (b, 9) - 7 > 0);
  OK (__builtin_fwrite (b, 1, 0, stdout) - 1 > 0);
  OK (sizeof (__builtin_strnlen (b, 9)) == 8 && sizeof (__builtin_fwrite (b, 1, 0, stdout)) == 8);
  OK (*__builtin_index (b, 'c') == 'c' && __builtin_index (b, 'c') - b == 2);
  OK (*__builtin_rindex (b, 'b') == 'b' && __builtin_rindex (b, 'b') - b == 4);
  OK (__builtin_stpcpy (c, b)[-1] == 'c' && __builtin_stpcpy (c, b) - c == 6);
  OK ((char *) __builtin_mempcpy (c, b, 4) - c == 4);
  OK (__builtin_strdup (b)[1] == 'b' && __builtin_strndup (b, 2)[2] == 0);
  OK (__builtin_imaxabs (big) == 5000000000 && sizeof (__builtin_imaxabs (big)) == 8);
  /* the arguments: a double to size_t, to int, to a long */
  OK (__builtin_strnlen (b, nine) == 6 && __builtin_strnlen (b, three) == 3);
  OK (__builtin_strncasecmp ("abcX", "ABCY", three) == 0);
  OK (__builtin_imaxabs (-three) == 3);
  OK (__builtin_ffs (nine + 7) == 5 && __builtin_toascii (three + 128) == 3);
  OK (__builtin_bcmp ("abcX", "abcY", three) == 0);
  return bad;
}
