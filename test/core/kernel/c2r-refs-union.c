// Members of a union share their bytes: no reference is made of one, in a local or a static, named or anonymous (SPEC.md §15.7.2).
// c2r-ref: both.a -
// c2r-ref: both.b -
// c2r-ref: anon.a -
// c2r-ref: anon.b -
// c2r-ref: only.a -
// c2r-ref: tail.v - declined
#include <stdio.h>
union pair { int all[4]; struct { int x, y; } a; struct { int p, q; } b; };
struct held { int tag; union { int i; unsigned u; }; };
static union pair s, t;
static struct held h;
static int both(int *a, const int *b) { *a = 1; int r = *b; *a = 2; return r * 10 + *b; }
static int anon(int *a, const unsigned *b) { *a = 3; int r = *b; *a = 4; return r * 10 + *b; }
static int only(int *a) { *a += 5; return *a; }
static int tail(int *v, int n) { int t = 0; for (int i = 0; i < n; i++) t += v[i]++; return t; }
int main(void) {
  union pair l = {.a = {7, 8}};
  s.b.p = 9; h.u = 9;
  int r = both(&s.a.x, &s.b.p);
  printf("%d %d %d %d\n", r, anon(&h.i, &h.u), only(&s.a.y), only(&l.a.x) + tail(&t.all[1], 2));
  return 0;
}
