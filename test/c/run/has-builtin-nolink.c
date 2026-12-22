/* ci-run verdict: exit 0. __has_builtin (__builtin_roundeven), a builtin gcc 15.2 can't link on musl: this file has no gcc
   record (test/reap/cells.edn's :ref-runs-extra; don't record one, it would be the link's failure). gcc's __has_builtin
   answers 1 for __builtin_roundeven, so gcc takes the call, and musl 1.2.6 has no roundeven: main's run of the pinned gcc
   15.2 (2026-12-20, when this row was in has-builtin-agrees.c) ended in ld's "undefined reference to `roundeven'"; with a
   stub that defines it gcc's output is ci's. ci answers 0 (c/target/has.tsv doesn't hold the name) and takes the fallback,
   which computes what the builtin does; a 1 would have its builder refuse the program (queue 854's fix round). */
#include <stdio.h>

int
main (void)
{
  volatile double h = 2.5;
#if __has_builtin (__builtin_roundeven)
  double re = __builtin_roundeven (h);
#else
  double re = h - 0.5;
#endif
  printf ("roundeven (2.5) %ld\n", (long) re);
  return re != 2;
}
