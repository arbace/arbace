/* GNU's `a ?: b` and a condition whose operand is a constant the checker alone knows (cgo-elvis-1226): the operand is the value
   too, so its truth (0 or 1) may not stand for it; and a long double's truth is its own, not that of the nearest double (1e-4000L
   is no zero). A program of bin/core-kernel cgo-sample's controls (faults elvis-truth, wide-truth): its run must equal ci's.
   Status 0 when ci agrees with gcc 15.2 (x86-64), else the first check that failed. */
#include <stdio.h>

static int n, bad;
static void is(int ok) { n++; if (!ok) { printf("check %d\n", n); if (!bad) bad = n; } }

enum { A = 3, B = A * 2 };

int main(void) {
  __int128 big = (__int128)1 << 100;
  is((2.5L ?: 5) == 2.5L);
  is((0.0L ?: 5) == 5);
  is((-0.0L ?: 5) == 5);
  is((1e-4000L ?: 5) != 5);
  is((1e-4000L ?: 5) > 0);
  is(((long double)A * 2 ?: 7) == 6);
  is((-2.5L ?: 5) == -2.5L);
  is((!0 ?: 7) == 1);
  is((!1 ?: 7) == 7);
  is((~0 ?: 7) == -1);
  is((-B ?: 7) == -6);
  is(((A > 1) + 4 ?: 7) == 5);
  is((sizeof(int[A]) ?: 7) == 12);
  is(((__int128)5 << 70 ?: 7) == (__int128)5 << 70);
  is(((__int128)0 ?: big) == big);
  is(((__int128)1 << 100 ? 3 : 4) == 3);
  is((1e-4000L ? 3 : 4) == 3);
  is((-0.0L ? 3 : 4) == 4);
  is((0.25 ?: 7) == 0.25);
  is(((float)0.1 ?: 7) == (float)0.1);
  if (1e-4000L) is(1); else is(0);
  if (0.0L) is(0); else is(1);
  is((1e-4000L && 1) == 1);
  is((1e-4000L || 0) == 1);
  is(!1e-4000L == 0);
  printf("%d checks, %d bad\n", n, bad);
  return bad;
}
