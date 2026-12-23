/* ci-run verdict: exit 0. _Generic's chosen association as an lvalue (the 12-22 sweep's row 19, review-c-volatile-1222):
   `_Generic (0, int: g) = 3` is an assignment to g, as gcc 15.2 runs it (C23 6.5.2.1p4: the result is an lvalue when the
   chosen expression is one); the builder refused it, "not a place". Assignment, compound assignment, ++, the address, a
   member and an element. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
struct s { int a, b; };
int main(void) {
  int g = 1; long h = 2; struct s st = {5, 6}; int arr[3] = {7, 8, 9};
  _Generic(0, int: g) = 3; want("_Generic(0, int: g) = 3", g, 3);
  _Generic(0L, int: g, long: h) += 10; want("_Generic(0L, ...: h) += 10", h, 12);
  _Generic(g, default: g)++; want("_Generic(g, default: g)++", g, 4);
  int *p = &_Generic(1.0, double: g, int: h); *p = 40; want("&_Generic(...)", g, 40);
  _Generic(0, int: st).b = 60; want("_Generic(0, int: st).b = 60", st.b, 60);
  _Generic(0, int: arr)[2] = 90; want("_Generic(0, int: arr)[2] = 90", arr[2], 90);
  _Generic(0, int: arr[1]) = 80; want("_Generic(0, int: arr[1]) = 80", arr[1], 80);
  return bad;
}
