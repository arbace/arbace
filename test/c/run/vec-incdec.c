/* ci-run verdict: exit 0. GNU's ++ and -- of a vector (the 12-22 sweep's row 18, review-c-volatile-1222): each lane's, as
   gcc 15.2 runs `v4 v = {1,2,3,4}; v++;` (v[3] 5); the builder crashed ("No matching clause: :m"). Prefix and postfix,
   integer and floating lanes, a volatile one, through a pointer. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
typedef int v4 __attribute__((vector_size(16)));
typedef unsigned char u16v __attribute__((vector_size(16)));
typedef double v2d __attribute__((vector_size(16)));
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  v4 v = {1, 2, 3, 4};
  v++; want("v++ v[3]", v[3], 5); want("v++ v[0]", v[0], 2);
  v4 o = v++; want("o = v++ o[1]", o[1], 3); want("o = v++ v[1]", v[1], 4);
  v4 p = ++v; want("p = ++v p[2]", p[2], 6); want("p = ++v v[2]", v[2], 6);
  v4 q = v--; want("q = v-- q[3]", q[3], 7); want("q = v-- v[3]", v[3], 6);
  --v; want("--v v[0]", v[0], 2);
  u16v c = {0, 255}; c++; want("u8 lanes c[0]", c[0], 1); want("u8 lanes c[1]", c[1], 0);
  v2d d = {0.5, -1}; d--; want("double lanes d[0]*2", (long long)(d[0] * 2), -1); want("double lanes d[1]", (long long)d[1], -2);
  volatile v4 w = {10, 20, 30, 40}; w++; want("volatile w[2]", w[2], 31);
  v4 *pv = &v; (*pv)++; ++*pv; want("(*pv)++, ++*pv v[1]", v[1], 5);
  return bad;
}
