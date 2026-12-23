// cgo's reference rungs (doc/core/SPEC.md §15.7.3), from the review of refs-go-1222: a chain of 20 functions, each given two objects, the first object's address also kept: each round of cgo's
// decline loop finds one more object in crt's memory (every parameter so given is declined at once, crt-declines: two rounds)
#include <stdio.h>
struct s { int v; };
static struct s *kept;
static void keep(struct s *p) { kept = p; }
static int f1(const struct s *p) { return p->v * 1; }
static int f2(const struct s *p) { return p->v * 2; }
static int f3(const struct s *p) { return p->v * 3; }
static int f4(const struct s *p) { return p->v * 4; }
static int f5(const struct s *p) { return p->v * 5; }
static int f6(const struct s *p) { return p->v * 6; }
static int f7(const struct s *p) { return p->v * 7; }
static int f8(const struct s *p) { return p->v * 8; }
static int f9(const struct s *p) { return p->v * 9; }
static int f10(const struct s *p) { return p->v * 10; }
static int f11(const struct s *p) { return p->v * 11; }
static int f12(const struct s *p) { return p->v * 12; }
static int f13(const struct s *p) { return p->v * 13; }
static int f14(const struct s *p) { return p->v * 14; }
static int f15(const struct s *p) { return p->v * 15; }
static int f16(const struct s *p) { return p->v * 16; }
static int f17(const struct s *p) { return p->v * 17; }
static int f18(const struct s *p) { return p->v * 18; }
static int f19(const struct s *p) { return p->v * 19; }
static int f20(const struct s *p) { return p->v * 20; }
int main(void) {
  struct s o0 = {1}, o1 = {2}, o2 = {3}, o3 = {4}, o4 = {5}, o5 = {6}, o6 = {7}, o7 = {8}, o8 = {9}, o9 = {10}, o10 = {11}, o11 = {12}, o12 = {13}, o13 = {14}, o14 = {15}, o15 = {16}, o16 = {17}, o17 = {18}, o18 = {19}, o19 = {20}, o20 = {21};
  keep(&o0);
  long t = 0;
  t += f1(&o0); t += f1(&o1);
  t += f2(&o1); t += f2(&o2);
  t += f3(&o2); t += f3(&o3);
  t += f4(&o3); t += f4(&o4);
  t += f5(&o4); t += f5(&o5);
  t += f6(&o5); t += f6(&o6);
  t += f7(&o6); t += f7(&o7);
  t += f8(&o7); t += f8(&o8);
  t += f9(&o8); t += f9(&o9);
  t += f10(&o9); t += f10(&o10);
  t += f11(&o10); t += f11(&o11);
  t += f12(&o11); t += f12(&o12);
  t += f13(&o12); t += f13(&o13);
  t += f14(&o13); t += f14(&o14);
  t += f15(&o14); t += f15(&o15);
  t += f16(&o15); t += f16(&o16);
  t += f17(&o16); t += f17(&o17);
  t += f18(&o17); t += f18(&o18);
  t += f19(&o18); t += f19(&o19);
  t += f20(&o19); t += f20(&o20);
  printf("%ld %d\n", t, kept->v);
  return 0;
}
