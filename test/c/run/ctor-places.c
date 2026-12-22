/* ci-run verdict: exit 0. constructor, destructor and cleanup written inside the declarator (870's review, F1): after the `*`, after a
   `(`, before the name; each is the declaration's (gcc 15.2, c/c-decl.cc:7235, attribs.cc:777). [[gnu::...]] after the `*` is not. */
#include <stdio.h>
#include <stdlib.h>
static int n;
#define A(x) __attribute__ ((x))
void *A (constructor) f (void) { n += 1; return 0; }
void A (constructor) *g (void) { n += 10; return 0; }
void *(A (constructor) h) (void) { n += 100; return 0; }
static int *A (constructor (200)) A (noinline) s (void) { if (n) abort (); n += 1000; return 0; }
void (*A (constructor) k (void)) (int) { n += 10000; return 0; }
int *A (constructor) d (void);
int *d (void) { n += 100000; return 0; }
void *[[gnu::constructor]] t (void) { n += 1000000; return 0; }
static int ended;
void *A (destructor) e (void) { if (ended != 1) _Exit (3); return 0; }
static void c (int **p) { n += **p; }
int main (void) {
  if (n != 111111) { printf ("constructors: %d\n", n); return 1; }
  int v = 5;
  { int *A (cleanup (c)) p = &v; }
  if (n != 111116) return 2;
  ended = 1;
  return 0;
}
