/* Item 226 (doc/core/SPEC.md §15.22): what a destructor prints after main returns reaches the output (musl's exit flushes stdio
   after .fini_array), and _exit runs none: the second destructor ends the run with main's count. A constructor's work is seen by
   main. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
#include <unistd.h>

static int ran, calls;

__attribute__ ((constructor)) static void c (void) { ran = 41; }
__attribute__ ((destructor (200))) static void d (void) { printf ("destructor after %d calls\n", calls); }
__attribute__ ((destructor (300))) static void e (void) { printf ("first, then d\n"); }

static int add (int x) { calls++; return x + 1; }

int
main (void)
{
  printf ("main sees %d\n", add (ran));
  return 0;
}
