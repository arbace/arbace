// cpp-diff-1223: volatile member functions told apart in calls, overriding, definitions and names; a function's name bound by reference
#include <initializer_list>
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
namespace cp9 {
extern "C" int printf(const char *, ...);
struct A { int a; int f() { return 1; } int f() const { return 2; } A(int x) : a(x) {} A(const A &o) : a(o.a) {} A(A &&o) : a(o.a + 100) { o.a = 0; } };
static int g(A &) { return 1; } static int g(const A &) { return 2; } static int g(A &&) { return 3; } static int g(const A &&) { return 4; }
static int fn(const A x) { return x.f() * 10 + g(x); } template <class T> static int ft(const T x) { return x.f() * 10 + g(x) + 100 * g(static_cast<const T &&>(x)); } struct M { template <class T> int mt(const T x) const { return x.f(); } int m(const A x); M(const A x) { printf("%d ", x.f()); } int operator()(const A x) { return x.f(); } }; int M::m(const A x) { return x.f(); }
template <class T> struct Q { int q(const T x) { return x.f(); } int r(const T x); }; template <class T> int Q<T>::r(const T x) { return x.f(); }
static A ret(const A x) { return x; }
int run() { A a(1); M m(a); auto l = [](const A x) { return x.f() * 10 + g(x); }; auto gl = [](const auto x) { return x.f() * 10 + g(x); }; auto tl = []<class T>(const T x) { return x.f(); }; auto dl = [](const A x, const decltype(a) y) { return x.f() + y.f(); };
 printf("%d %d %d %d %d ", fn(a), ft(a), m.mt(a), m.m(a), m(a)); printf("%d %d %d %d %d %d ", l(a), gl(a), tl(a), dl(a, a), Q<A>().q(a), Q<A>().r(a)); printf("%d\n", ret(a).a);
 try { throw A(3); } catch (const A x) { printf("%d ", x.f()); } for (const A x : {A(1), A(2)}) printf("%d ", x.f()); if (const A x = a; true) printf("%d ", x.f()); static const A s(4); printf("%d ", s.f()); const A arr[2] = {A(1), A(2)}; printf("%d ", arr[1].f()); const A &&r = A(5); printf("%d %d\n", r.f(), g(static_cast<const A &&>(r))); return 0; }
}
int main() {
  try { printf("vo1\n"); vo1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("fn1\n"); fn1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bf1\n"); bf1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cp9\n"); cp9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
