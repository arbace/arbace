// noexcept(e) of a call whose arguments make implicit calls (review N2a), in a lambda-declarator and a function's: a copy
// constructor, operator new, a user operator+, a conversion function, each not noexcept (0), their noexcept kin (1), a
// scalar (1); [expr.unary.noexcept]/2 with [except.spec]/6: 0 0 0 0 1 1 1 1 | 0 0 0 0 1 1 1
#include <cstdio>
struct C { C() {} C(const C &) {} };
struct C2 { C2() {} C2(const C2 &) noexcept {} };
struct N { int v; };
N operator+(N x, N y) { return {x.v + y.v}; }
struct M { int v; };
M operator+(M x, M y) noexcept { return {x.v + y.v}; }
struct Cv { operator int() const { return 1; } };
struct Cv2 { operator int() const noexcept { return 1; } };
void g(C) noexcept {}
void g2(C2) noexcept {}
void h(int *) noexcept {}
void k(N) noexcept {}
void k2(M) noexcept {}
void m(int) noexcept {}
C c; C2 c2; N a{1}, b{2}; M ma{1}, mb{2}; Cv cv; Cv2 cv2; int i0 = 0;
void f1() noexcept(noexcept(g(c))) {}
void f2() noexcept(noexcept(h(new int))) {}
void f3() noexcept(noexcept(k(a + b))) {}
void f4() noexcept(noexcept(m(cv))) {}
void f5() noexcept(noexcept(g2(c2))) {}
void f6() noexcept(noexcept(k2(ma + mb))) {}
void f7() noexcept(noexcept(m(i0))) {}
int main() {
  auto l1 = []() noexcept(noexcept(g(c))) {};
  auto l2 = []() noexcept(noexcept(h(new int))) {};
  auto l3 = []() noexcept(noexcept(k(a + b))) {};
  auto l4 = []() noexcept(noexcept(m(cv))) {};
  auto l5 = []() noexcept(noexcept(g2(c2))) {};
  auto l6 = []() noexcept(noexcept(k2(ma + mb))) {};
  auto l7 = []() noexcept(noexcept(m(cv2))) {};
  auto l8 = []() noexcept(noexcept(m(i0))) {};
  std::printf("%d %d %d %d %d %d %d %d | %d %d %d %d %d %d %d\n", (int)noexcept(l1()), (int)noexcept(l2()), (int)noexcept(l3()), (int)noexcept(l4()),
              (int)noexcept(l5()), (int)noexcept(l6()), (int)noexcept(l7()), (int)noexcept(l8()), (int)noexcept(f1()), (int)noexcept(f2()),
              (int)noexcept(f3()), (int)noexcept(f4()), (int)noexcept(f5()), (int)noexcept(f6()), (int)noexcept(f7()));
}
