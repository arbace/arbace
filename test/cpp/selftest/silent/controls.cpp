// cpp-silent-1224's controls: the cures' paths besides the findings' own (a weak definition, a cleanup left by return and by break
// and run before a destructor, a case range beside single cases and an empty one, an overflow builtin that fits, priorities written
// as literals)
#include <stdio.h>
extern "C" int wdef() __attribute__((weak));
extern "C" int wdef() { return 7; }
static void cl(int *p) { printf("cl %d\n", *p); }
struct D { ~D() { printf("~D\n"); } };
static int early(int x) {
  int v __attribute__((cleanup(cl))) = x;
  if (x > 0) return x * 2;
  return -1;
}
static int sw(int x) {
  switch (x) { case 5 ... 4: return 1; case 0: return 2; case 1 ... 1: return 3; case 2 ... 9: return 4; default: return 5; }
}
__attribute__((constructor(300))) static void c300() { printf("constructor 300\n"); }
__attribute__((constructor(0x65))) static void c101() { printf("constructor 0x65\n"); }
int main() {
  printf("%d %d\n", wdef != nullptr, wdef());
  printf("%d\n", early(3));
  for (int i = 0; i < 3; i++) { int w __attribute__((cleanup(cl))) = 10 + i; if (i == 1) break; }
  { D d; int u __attribute__((cleanup(cl))) = 20; }
  printf("%d %d %d %d %d\n", sw(0), sw(1), sw(4), sw(9), sw(10));
  long long r; unsigned char c;
  bool o1 = __builtin_mul_overflow(3000000000LL, 3, &r);
  printf("%d %lld ", o1, r);
  bool o2 = __builtin_add_overflow(200, 55, &c);
  printf("%d %d\n", o2, c);
  bool o3 = __builtin_add_overflow(200, 56, &c);
  printf("%d %d\n", o3, c);
  return 0;
}
