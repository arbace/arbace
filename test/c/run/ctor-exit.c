/* ci-run verdict: exit 5. exit called by a constructor (queue 870): main never runs and neither do the constructors after it, the
   destructors do, all of them, after the atexit functions (musl 1.2.6's exit.c: __funcs_on_exit, then __libc_exit_fini; gcc
   15.2's doc/extend.texi:2043, a destructor is called "after main () completes or exit () is called"). The last destructor
   ends the program with _exit (5) when the order was right. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref
   --corpus ci-run --only ctor-exit.c). */
#include <stdlib.h>
#include <unistd.h>

static int step;

__attribute__ ((destructor (101))) static void d1 (void) { _exit (step == 4 ? 5 : 1); }
__attribute__ ((destructor)) static void d2 (void) { step = step == 3 ? 4 : -1; }
static void h (void) { step = step == 2 ? 3 : -1; }

__attribute__ ((constructor (101))) static void c1 (void) { step = 1; atexit (h); }
__attribute__ ((constructor (102))) static void c2 (void) { step = step == 1 ? 2 : -1; exit (0); }
__attribute__ ((constructor)) static void c3 (void) { _exit (2); }

int
main (void)
{
  return 3;
}
