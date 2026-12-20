/* ci-run verdict: exit 0. Builtins cc's prelude has as macros (queue 874): __builtin_va_copy of an array, a structure's member and
   inside an expression; __builtin_huge_vall's type; va_arg of a type that ends in a function's or an array's suffix. */
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) abort (); } while (0)
#define COPY(a, b) __builtin_va_copy (a, b); int z = 0
#define KIND(x) _Generic (x, float: 1, double: 2, long double: 3, default: 4)
struct h { int n; va_list ap; };

static int twice (int a) { return 2 * a; }

static void
f (int n, ...)
{
  va_list ap, aq, v[2];
  struct h h;
  va_start (ap, n);
  COPY (aq, ap);
  int i = (va_copy (h.ap, ap), 1);
  if (n)
    va_copy (v[i], ap);
  else
    abort ();
  CHECK (va_arg (ap, int) == 4 && va_arg (aq, int) == 4 && va_arg (h.ap, int) == 4 && va_arg (v[1], int) == 4 && z == 0);
  int (*p) (int) = va_arg (ap, int (*) (int));
  int (*q)[2] = va_arg (ap, int (*)[2]);
  CHECK (p (3) == 6 && (*q)[1] == 8);
  CHECK (va_arg (aq, int (*) (int)) == twice);
  va_end (ap);
  va_end (aq);
  va_end (h.ap);
  va_end (v[1]);
}

int
main (void)
{
  int a[2] = { 7, 8 };
  f (1, 4, twice, &a);
  CHECK (KIND (__builtin_huge_vall ()) == 3 && KIND (HUGE_VALL) == 3 && KIND (HUGE_VAL) == 2 && KIND (-HUGE_VALL) == 3);
  CHECK (sizeof (__builtin_huge_vall ()) == sizeof (long double) && HUGE_VALL > 1);
  return 0;
}
