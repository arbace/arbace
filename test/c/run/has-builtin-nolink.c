/* ci-run verdict: exit 0. __has_builtin (__builtin_roundeven), a builtin gcc 15.2 folds of a constant and can't link on musl of
   anything else (musl 1.2.6 has no roundeven: main's run of the pinned gcc 15.2, 2026-12-20, ended in ld's "undefined
   reference to `roundeven'"). ci answers 1 as gcc does since c-front-silent-1224 (it answered 0 and took the fallback in
   silence) and folds the constant's call; a call of a variable's it refuses by name. The file has no gcc record
   (test/reap/cells.edn's :ref-runs-extra), of when it called roundeven of a volatile. */
#include <stdio.h>

int
main (void)
{
#if __has_builtin (__builtin_roundeven)
  double re = __builtin_roundeven (2.5);
#else
  double re = 0;
#endif
  printf ("roundeven (2.5) %ld\n", (long) re);
  return re != 2;
}
