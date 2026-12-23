/* Item 226 (doc/core/SPEC.md §15.22): exit called by a constructor: main never runs and neither do the constructors after it;
   the destructors do, all of them, after the atexit functions (musl 1.2.6's exit.c: __funcs_on_exit, then __libc_exit_fini,
   then stdio's flush; gcc 15.2's extend.texi: a destructor runs "after main () completes or exit () is called"). Each step
   printed, the last destructor's status 5 when the order was gcc's (test/c/run/ctor-exit.c's rules). Arbace's own, EPL-1.0.
   Linked dynamically the same C ends with 0: musl's loader (ldso/dynlink.c's __libc_exit_fini) passes over a program whose
   constructors have not all returned, so neither destructor runs; gcc 15.2's two programs say so, and rustc's link is dynamic.
   c2r-rustc: dynamic
   c2r-run: equal */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int step;

__attribute__ ((destructor (101))) static void d1 (void) { printf ("d1 %d\n", step); fflush (stdout); _exit (step == 4 ? 5 : 1); }
__attribute__ ((destructor)) static void d2 (void) { printf ("d2 %d\n", step); step = step == 3 ? 4 : -1; }
static void h (void) { printf ("h %d\n", step); step = step == 2 ? 3 : -1; }

__attribute__ ((constructor (101))) static void c1 (void) { printf ("c1\n"); step = 1; atexit (h); }
__attribute__ ((constructor (102))) static void c2 (void) { printf ("c2 %d\n", step); step = step == 1 ? 2 : -1; exit (0); }
__attribute__ ((constructor)) static void c3 (void) { printf ("c3\n"); _exit (2); }

int
main (void)
{
  printf ("main\n");
  return 3;
}
