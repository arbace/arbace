/* ci-run verdict: exit 0. What leaves a cleanup's scope and runs no handler (queue 870, after-tag 201): longjmp and a nested
   function's goto out of the function that called it (gcc 15.2's tree-eh.cc:604: the queue of a TRY_FINALLY's exits holds the
   labels of its own function's gotos; -fexceptions' unwinding isn't C's default, doc/extend.texi:7216), exit in the scope, whose
   atexit function ends the program here by what it counted. gcc 15.2's run is owed to the oracle tier. */
#include <setjmp.h>
#include <stdlib.h>
#include <unistd.h>

static int n, ok;
static void h (int *p) { n += *p; }
static jmp_buf jb;

static void
jumps (void)
{
  int a __attribute__ ((cleanup (h))) = 1;
  longjmp (jb, 1);
}

static int
nonlocal (void)
{
  __label__ out;
  auto void inner (void);
  void inner (void) { int d __attribute__ ((cleanup (h))) = 100; goto out; }
  {
    int b __attribute__ ((cleanup (h))) = 10;
    inner ();
  }
  return 1;
out:
  return 2;
}

static void
last (void)
{
  _exit (ok == 2 && n == 0 ? 0 : 1);
}

int
main (void)
{
  int c __attribute__ ((cleanup (h))) = 1000;
  atexit (last);
  if (setjmp (jb) == 0)
    jumps ();
  else
    ok++;
  if (nonlocal () == 2)
    ok++;
  exit (3);
}
