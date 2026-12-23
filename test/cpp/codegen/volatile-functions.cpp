// cpp-diff-1223: volatile member functions told apart in calls, overriding, definitions and names; a function's name bound by reference
#include <cstdio>
namespace vo1 {
extern "C" int printf(const char *, ...);
struct S { int m(int) { return 1; } int m(int) volatile { return 2; } int m(int) const { return 3; } int m(int) const volatile { return 4; } int n() volatile { return m(0); } int o(int) volatile; int o(int); virtual int v() volatile { return 5; } virtual int v() { return 6; } int k() const { return 7; } int k() const volatile { return 8; } };
int S::o(int) { return 9; } int S::o(int) volatile { return 10; } struct D : S { int v() volatile override { return 11; } };
template <class T> struct Q { int a(); int a() volatile; }; template <class T> int Q<T>::a() { return 12; } template <class T> int Q<T>::a() volatile { return 13; }
int run() { S s; volatile S v; const S c{}; const volatile S cv{}; printf("%d %d %d %d %d %d\n", s.m(0), v.m(0), c.m(0), cv.m(0), s.n(), v.n()); printf("%d %d %d %d\n", s.o(1), v.o(1), s.k(), v.k()); D d; S &r = d; volatile S &q = d; printf("%d %d\n", r.v(), q.v()); Q<int> a; volatile Q<int> b; printf("%d %d\n", a.a(), b.a()); int (S::*p)(int) volatile = &S::m; int (S::*p2)(int) = &S::m; printf("%d %d\n", (s.*p)(1), (s.*p2)(1)); return 0; }
}
namespace fn1 {
extern "C" int printf(const char *, ...);
static int fp(int q) { return q; } struct O { static int f(bool) { return 1; } template <class T> static int f(T &&) { return 2; } static int g(const void *) { return 1; } static int g(int (&)(int)) { return 3; } static int g(int (*)(int)) { return 4; } static int h(int (&&)(int)) { return 5; } static int h(int (&)(int)) { return 6; } static int k(bool) { return 1; } template <class T> static int k(T) { return 7; } template <class T> static int k2(const T &) { return 8; } static int k2(bool) { return 1; } };
int run() { printf("%d %d %d %d %d\n", O::f(fp), O::f(&fp), O::h(fp), O::k(fp), O::k2(fp)); int a[3] = {}; printf("%d %d %d\n", O::f(a), O::k(a), O::k2(a)); return 0; }
}
namespace bf1 {
extern "C" int printf(const char *, ...);
int run() { volatile bool v = 1; bool b = v; int i = 7; { bool r = 0; r = b; printf("%d\n", r); } { bool r = false; r |= b; r ^= 1; printf("%d\n", r); } { int r = i; r = b; printf("%d\n", r); } { struct { bool b : 1; unsigned u : 3; } s{b, 5}; bool x = s.b; s.b = !b; printf("%d %d %d\n", x, s.b, s.u); } { bool r = 0; r = i; printf("%d\n", r); } { bool r = (b, b); bool q = b ? b : v; r = q = b; printf("%d %d\n", r, q); } return 0; }
}
int main() {
  try { printf("vo1\n"); vo1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("fn1\n"); fn1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bf1\n"); bf1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
