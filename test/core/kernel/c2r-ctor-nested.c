/* Item 226 (doc/core/SPEC.md §15.22): a nested function made a constructor (GNU C takes its attributes; gcc emits its entry with
   its parent, test/c/run/ctor-nested.c): its entry would call it outside its parent's frame, which c2r refuses by name, as cgo
   does. Arbace's own, EPL-1.0.
   c2r-expect: (outer) not-yet attribute constructor: a nested function of outer is a constructor: its entry would call it outside its parent's frame */
#include <stdio.h>

static int n;

static void
outer (void)
{
  __attribute__ ((constructor)) void inner (void) { n = 3; }
  inner ();
}

int
main (void)
{
  outer ();
  printf ("%d\n", n);
  return 0;
}
