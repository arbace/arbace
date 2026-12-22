// Twenty calls, each lending the object the next one lends too, the first's kept: the refusals pass down the chain (SPEC.md §15.7.2).
// Then twenty more called from run, each lent an object only a pointer read from memory reaches: refused in one round.
// c2r-ref: f1.a - borrow address-kept
// c2r-ref: f10.a ref-mut
// c2r-ref: g1.a - declined
// c2r-ref: g20.a - declined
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
static int g1(const int *a) { return *a + 1; }
static int g2(const int *a) { return *a + 2; }
static int g3(const int *a) { return *a + 3; }
static int g4(const int *a) { return *a + 4; }
static int g5(const int *a) { return *a + 5; }
static int g6(const int *a) { return *a + 6; }
static int g7(const int *a) { return *a + 7; }
static int g8(const int *a) { return *a + 8; }
static int g9(const int *a) { return *a + 9; }
static int g10(const int *a) { return *a + 10; }
static int g11(const int *a) { return *a + 11; }
static int g12(const int *a) { return *a + 12; }
static int g13(const int *a) { return *a + 13; }
static int g14(const int *a) { return *a + 14; }
static int g15(const int *a) { return *a + 15; }
static int g16(const int *a) { return *a + 16; }
static int g17(const int *a) { return *a + 17; }
static int g18(const int *a) { return *a + 18; }
static int g19(const int *a) { return *a + 19; }
static int g20(const int *a) { return *a + 20; }
static int run(const struct cell *s) { return g1(&s->next->v) + g2(&s->next->v) + g3(&s->next->v) + g4(&s->next->v) + g5(&s->next->v) + g6(&s->next->v) + g7(&s->next->v) + g8(&s->next->v) + g9(&s->next->v) + g10(&s->next->v) + g11(&s->next->v) + g12(&s->next->v) + g13(&s->next->v) + g14(&s->next->v) + g15(&s->next->v) + g16(&s->next->v) + g17(&s->next->v) + g18(&s->next->v) + g19(&s->next->v) + g20(&s->next->v); }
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
  struct cell p = {41, 0}, q = {0, &p};
  printf("%d\n", run(&q));
  return 0;
}
