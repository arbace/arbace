// Twenty calls, each lending the object the next one lends too, the first's kept: the refusals pass down the chain (SPEC.md §15.7.2).
// Then forty-five called from run, each given an object of its own twice at an index with an effect, which the printer alone
// refuses: all in one round, for after forty rounds the program would have no reference at all.
// c2r-ref: f1.a - borrow address-kept
// c2r-ref: f10.a ref-mut
// c2r-ref: g1.a - declined
// c2r-ref: g45.a - declined
#include <stdio.h>
struct cell { int v; struct cell *next; };
static int seen(const struct cell *c) { return c->v; }
static void f1(struct cell *a, struct cell *b) { a->v += 1; b->v += a->v; }
static void f2(struct cell *a, struct cell *b) { a->v += 2; b->v += a->v; }
static void f3(struct cell *a, struct cell *b) { a->v += 3; b->v += a->v; }
static void f4(struct cell *a, struct cell *b) { a->v += 4; b->v += a->v; }
static void f5(struct cell *a, struct cell *b) { a->v += 5; b->v += a->v; }
static void f6(struct cell *a, struct cell *b) { a->v += 6; b->v += a->v; }
static void f7(struct cell *a, struct cell *b) { a->v += 7; b->v += a->v; }
static void f8(struct cell *a, struct cell *b) { a->v += 8; b->v += a->v; }
static void f9(struct cell *a, struct cell *b) { a->v += 9; b->v += a->v; }
static void f10(struct cell *a, struct cell *b) { a->v += 10; b->v += a->v; }
static void f11(struct cell *a, struct cell *b) { a->v += 11; b->v += a->v; }
static void f12(struct cell *a, struct cell *b) { a->v += 12; b->v += a->v; }
static void f13(struct cell *a, struct cell *b) { a->v += 13; b->v += a->v; }
static void f14(struct cell *a, struct cell *b) { a->v += 14; b->v += a->v; }
static void f15(struct cell *a, struct cell *b) { a->v += 15; b->v += a->v; }
static void f16(struct cell *a, struct cell *b) { a->v += 16; b->v += a->v; }
static void f17(struct cell *a, struct cell *b) { a->v += 17; b->v += a->v; }
static void f18(struct cell *a, struct cell *b) { a->v += 18; b->v += a->v; }
static void f19(struct cell *a, struct cell *b) { a->v += 19; b->v += a->v; }
static void f20(struct cell *a, struct cell *b) { a->v += 20; b->v += a->v; }
#define G(n) static int g##n(int *a, int *b) { *a += n; *b += 1; return *a + *b; }
G(1) G(2) G(3) G(4) G(5) G(6) G(7) G(8) G(9) G(10) G(11) G(12) G(13) G(14) G(15)
G(16) G(17) G(18) G(19) G(20) G(21) G(22) G(23) G(24) G(25) G(26) G(27) G(28) G(29) G(30)
G(31) G(32) G(33) G(34) G(35) G(36) G(37) G(38) G(39) G(40) G(41) G(42) G(43) G(44) G(45)
static int calls;
static int same(void) { calls++; return 1; }
#define C(n) { int m[2][2] = {{0}}; t += g##n(&m[same()][0], &m[same()][1]); }
static int run(void) {
  int t = 0;
  C(1) C(2) C(3) C(4) C(5) C(6) C(7) C(8) C(9) C(10) C(11) C(12) C(13) C(14) C(15)
  C(16) C(17) C(18) C(19) C(20) C(21) C(22) C(23) C(24) C(25) C(26) C(27) C(28) C(29) C(30)
  C(31) C(32) C(33) C(34) C(35) C(36) C(37) C(38) C(39) C(40) C(41) C(42) C(43) C(44) C(45)
  return t + calls;
}
int main(void) {
  struct cell o0 = {0, 0}, o1 = {1, 0}, o2 = {2, 0}, o3 = {3, 0}, o4 = {4, 0}, o5 = {5, 0}, o6 = {6, 0}, o7 = {7, 0}, o8 = {8, 0}, o9 = {9, 0}, o10 = {10, 0}, o11 = {11, 0}, o12 = {12, 0}, o13 = {13, 0}, o14 = {14, 0}, o15 = {15, 0}, o16 = {16, 0}, o17 = {17, 0}, o18 = {18, 0}, o19 = {19, 0}, o20 = {20, 0};
  o0.next = &o1; o1.next = &o0;
  f1(&o0, &o1);
  f2(&o1, &o2);
  f3(&o2, &o3);
  f4(&o3, &o4);
  f5(&o4, &o5);
  f6(&o5, &o6);
  f7(&o6, &o7);
  f8(&o7, &o8);
  f9(&o8, &o9);
  f10(&o9, &o10);
  f11(&o10, &o11);
  f12(&o11, &o12);
  f13(&o12, &o13);
  f14(&o13, &o14);
  f15(&o14, &o15);
  f16(&o15, &o16);
  f17(&o16, &o17);
  f18(&o17, &o18);
  f19(&o18, &o19);
  f20(&o19, &o20);
  printf("%d %d\n", seen(o0.next->next), seen(&o20));
  printf("%d\n", run());
  return 0;
}
