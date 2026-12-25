/* A function that never returns as a function pointer: Rust's `fn(..) -> !` is no `fn(..)` (rustc's E0308). The C library's, one's own by
   _Noreturn, by C23's and by GNU's attribute; an argument, an object, a static's table, a comparison, called. And a static function
   pointer whose initializer is C23's nullptr or a null `void *`, refused before (c2r-vla-params-1225). gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

static int (*later) (int) = nullptr;
static void (*none) (int) = (void *) 0;
static int inc (int a) { return a + 1; }
static _Noreturn void die (int c) { printf ("die %d\n", c); exit (c); }
[[noreturn]] static void quit (int c) { printf ("quit %d\n", c); exit (c + 1); }
__attribute__ ((noreturn)) static void stop (int c) { die (c + 2); }
static void back (int c) { printf ("back %d\n", c); }
static struct { const char *name; void (*run) (int); } table[] = { { "die", die }, { "back", back }, { "exit", exit }, { "stop", stop } };
static void run (int go, void (*f) (void)) { if (go) f (); else puts ("skip"); }
static void (*choose (int k)) (int) { return k ? quit : back; }

int main (void) {
  void (*p) (void) = abort, (*q) (int) = die;
  printf ("%d %d\n", later == nullptr, none == nullptr);
  later = inc;
  none = quit;
  printf ("%d %d %d\n", later (3), none == quit, q != exit);
  run (0, abort);
  printf ("%d %d\n", p == abort, table[2].run == exit);
  choose (0) (1);
  for (unsigned i = 1; i < sizeof table / sizeof *table; i += 2) table[i].run (0);
  return 9;
}
