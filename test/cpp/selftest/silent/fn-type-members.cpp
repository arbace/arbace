// cpp-decltype-function-1224: members whose type is a function type by a typedef, an alias or decltype: member functions,
// static, virtual and pure virtual ([dcl.fct]/16; `virtual F p = 0;` a pure-specifier, [class.abstract]/2)
#include <stdio.h>
typedef int F(int);
using G = int(int) const;
int nf(int x) noexcept { return x; }
struct B { virtual F p = 0; virtual F q; virtual decltype(nf) r; virtual ~B() {} };
int B::q(int x) { return x + 100; }
int B::r(int x) noexcept { return x + 300; }
struct D : B { int p(int x) override { return x + 10; } int q(int x) override { return x + 20; } int r(int x) noexcept override { return x + 30; } };
struct S {
  int v = 1;
  F f;
  G g;
  decltype(nf) h;
  static F s;
  static decltype(nf) t;
};
int S::f(int x) { return x + v; }
int S::g(int x) const { return x + 2 * v; }
int S::h(int x) noexcept { return x + 3 * v; }
int S::s(int x) { return x + 4; }
int S::t(int x) noexcept { return x + 5; }
int main() {
  S s; D d; B& b = d;
  printf("%d %d %d %d %d\n", s.f(0), s.g(0), s.h(0), S::s(0), S::t(0));
  printf("%d %d %d %d %d\n", b.p(1), b.q(1), d.B::q(1), b.r(1), d.B::r(1));
  printf("%d %d %d\n", (int)noexcept(s.h(0)), (int)noexcept(s.f(0)), (int)sizeof(S));
  int (S::*m)(int) = &S::f;
  printf("%d\n", (s.*m)(7));
  return 0;
}
