/* A store to a union's member (doc/core/SPEC.md §15.25): safe in Rust where the place is members alone and nothing is read (the
   Reference, "Unions"), so it needs no unsafe block, nor does its address, and a function that only writes one is safe; an array
   member's element, a value that reads one, a bit-field and a union behind a pointer keep theirs. Control union-block, by the words
   below (rustc's unused_unsafe counts it too). Arbace's own, EPL-1.0.
   c2r-text: x.i = 5;
   c2r-text: let q: *mut i32 = &raw mut a.i;
   c2r-text: fn only(v: i32) -> i32 {
   c2r-run: equal */
#include <stdio.h>
#include <string.h>

union in { int i; short h[2]; };
union u { int i; float f; unsigned char b[4]; struct { short lo, hi; } s; union in n; struct { unsigned a : 3, c : 5; } bits; };

static int only(int v) { union u x; x.i = v; x.s.hi = 2; x.n.i = 3; return v; }
static int address(int v) { union u a; int *q = &a.i; a.i = v; return *q; }
static void through(union u *p) { p->i = 6; p->s.lo = 1; }

int main(void) {
  union u x, y;
  x.i = 5; printf("%d\n", x.i);
  x.f = 1.5f; x.b[1] = 3; printf("%d\n", x.i);
  x.s.hi = 9; x.i += 2; x.s.lo++; printf("%d\n", x.i);
  y.i = x.i; y.n.h[1] = 7; printf("%d %d\n", y.i, only(4));
  printf("%d\n", address(8));
  y.bits.a = 5; y.bits.c = 9; printf("%d\n", y.i);
  through(&x); printf("%d %d\n", x.i, (x.i = 3));
  return 0;
}
