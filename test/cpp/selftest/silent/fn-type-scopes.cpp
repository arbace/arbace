// cpp-decltype-function-1224: a friend, an extern declaration and block-scope declarations whose type is a function type by a
// typedef or decltype declare functions; a parameter of such a type is adjusted to a pointer ([dcl.fct]/5)
#include <stdio.h>
typedef int F(int);
int nf(int x) noexcept { return x; }
class C { int k = 9; friend F fr; friend decltype(nf) fr2; public: int viaf(); };
int fr(int x) { C c; return c.k + x; }
int fr2(int x) noexcept { C c; return c.k * x; }
// (the friends are no members, [class.friend]/1: a member's lookup of fr and fr2 finds the namespace's)
int C::viaf() { return fr(1) + fr2(2); }
extern F e1;
extern decltype(nf) e2;
int e1(int x) { return x - 1; }
int e2(int x) noexcept { return x - 2; }
int bl(int x) { return x * 3; }
int call(F p, int x) { return p(x); }
int call2(decltype(nf) p, int x) { return p(x) + 1; }
int sz(F p) { return (int)sizeof p; }
int main() {
  F bl;
  decltype(nf) e2;
  printf("%d %d %d %d %d\n", fr(1), fr2(2), e1(10), e2(10), bl(2));
  printf("%d %d %d %d\n", call(bl, 3), call2(nf, 4), sz(bl), C().viaf());
  return 0;
}
