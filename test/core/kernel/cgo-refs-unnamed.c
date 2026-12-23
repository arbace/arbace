// cgo's reference rungs (doc/core/SPEC.md §15.7.2): printed parameters beside unnamed ones (C23 6.9.2p6), found by their
// place in the declarator's list, as cfacts' :i counts it, not among the named ones (the merge of c2r-left's param-slots; review
// rv-refs-go-2's rv-unnamed.c, its mutant M4 a goi-error). u6, variadic, is not printed.
#include <stdio.h>
struct pt { int x, y; };
static int u1(int, const struct pt *p) { return p->x * 10 + p->y; }
static int u2(const struct pt *p, int) { return p->x * 10 - p->y; }
static int u3(int, const struct pt *p, int, struct pt *q) { q->x += p->y; return q->x * 10 + p->x; }
static int u4(const struct pt *, const struct pt *q, int k) { return q->y * k; }
static void u5(int, int *o, int, int *r) { *o = 5; *r = 6; }
static int u6(int, const struct pt *p, ...) { return p->x; }
static int u7(const struct pt *p, int, const struct pt *q) { return p->x * 100 + q->y; }
int main(void) {
  struct pt a = { 1, 2 }, b = { 3, 4 }, c = { 5, 6 }, d = { 7, 8 }, e = { 9, 10 }, f = { 11, 12 }, g = { 13, 14 };
  struct pt h = { 15, 16 }, i = { 17, 18 }, j = { 19, 20 };
  int o1 = 0, o2 = 0;
  int r1 = u1(9, &a), r2 = u2(&b, 9), r3 = u3(1, &c, 2, &d), r4 = u4(&e, &f, 3);
  u5(0, &o1, 0, &o2);
  int r6 = u6(0, &g, 1, 2), r7 = u7(&h, 0, &i);
  printf("%d %d %d %d %d %d %d %d %d %d\n", r1, r2, r3, r4, o1, o2, r6, r7, d.x, j.x);
  return 0;
}
