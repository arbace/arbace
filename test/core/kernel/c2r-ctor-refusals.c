/* Item 226 (doc/core/SPEC.md §15.22): the constructors and destructors c2r refuses by name, each pinned: one with parameters
   (musl's start code passes none, so they hold whatever the registers do) and a weak one (its entry names a symbol another unit's
   strong definition may take). A nested function's: c2r-ctor-nested.c. Arbace's own, EPL-1.0.
   c2r-expect: (p) not-yet attribute constructor: the constructor p has parameters, which musl's start code does not pass
   c2r-expect: (q) not-yet attribute destructor: the destructor q is weak: its entry names a symbol another unit may define */
#include <stdio.h>

static int seen;
__attribute__ ((constructor)) static void p (int argc) { seen = argc > 0; }
__attribute__ ((destructor, weak)) void q (void) { printf ("q\n"); }

int
main (void)
{
  printf ("%d\n", seen);
  return 0;
}
