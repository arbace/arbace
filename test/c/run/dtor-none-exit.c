/* ci-run verdict: exit 0. _exit runs no destructor (queue 870): it ends the process (musl 1.2.6's _Exit.c), only exit goes over
   .fini_array (exit.c). The constructor did run: main's status is 1 otherwise. gcc 15.2's run is owed to the oracle tier
   (bin/ci record-ref --corpus ci-run --only dtor-none-exit.c). */
#include <stdlib.h>
#include <unistd.h>

static int ran;

__attribute__ ((constructor)) static void c (void) { ran = 1; }
__attribute__ ((destructor)) static void d (void) { _exit (3); }
static void h (void) { _exit (4); }

int
main (void)
{
  atexit (h);
  _exit (!ran);
}
