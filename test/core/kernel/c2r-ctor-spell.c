/* Item 226 (doc/core/SPEC.md §15.22): constructors and destructors spelled as C23 writes them (`[[gnu::constructor]]`) and inside a
   declarator, after its `*` or its `(` (test/c/run/ctor-places.c's places, gcc 15.2's c/c-decl.cc:7235): each the
   declaration's, which the old reading of c2r's (C2R_FAULT attr-places) did not see and the checker's list does. Each adds
   its digit once, before main; the destructor checks main ran. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
#include <stdlib.h>

static int n;
#define A(x) __attribute__ ((x))
[[gnu::constructor]] void f (void) { n += 1; }
void *A (constructor) g (void) { n += 10; return 0; }
void *(A (constructor) h) (void) { n += 100; return 0; }
static int *A (constructor (200)) s (void) { if (n) abort (); n += 1000; return 0; }
[[gnu::constructor (300)]] static void t (void) { n += 10000; }
static int ended;
[[gnu::destructor]] void e (void) { printf ("ended %d\n", ended); }

int
main (void)
{
  printf ("constructors: %d\n", n);
  ended = 1;
  return n != 11111;
}
