// cpp-diff-1223: what a built-in operator, a conversion and a braced list do not take makes a requirement false; the ranking of what they take
#include <cstdio>
namespace rq2 {
extern "C" int printf(const char *, ...);
template <class T> int a() { return requires(const T y) { y = 1; }; } template <class T> int b() { return requires(const T &y) { y = 1; }; } template <class T> int c(const T y) { return requires { y = 1; }; } template <class T> int d() { const T y = 1; return requires { y = 1; }; }
int run() { printf("%d %d %d %d\n", a<int>(), b<int>(), c(1), d<int>()); return 0; }
}
namespace rq3 {
extern "C" int printf(const char *, ...);
template <class T> int a() { return requires(const T y) { y = 1; } + 2 * requires(const T y, T z) { z = y; y++; } + 4 * requires(T const y) { y += 1; }; }
int run() { printf("%d %d\n", a<int>(), 1); return 0; }
}
namespace fc1 {
extern "C" int printf(const char *, ...);
template <class T> constexpr int ti(T x) { if constexpr (requires { x % 2; }) return (int)x; else return x > -1e9 && x < 1e9 ? (int)x : 7; }
template <class T> constexpr int tj(T x) { return x > -1e9 && x < 1e9 ? (int)x : 7; }
int run() { volatile float f = 5; volatile unsigned u = -8; auto r = f * u; printf("%d %d %d %d\n", ti(r), ti(r / 3), tj(r), tj(r / 3)); float g = r; int a = g > -1e9, b = g < 1e9; printf("%d %d %d\n", a, b, a && b ? 1 : 2); double d = g; printf("%d %d\n", d < 1e9, 1e9 > g); return 0; }
}
namespace bc1 {
extern "C" int printf(const char *, ...);
template <class T> int w(T x) { return (requires { x++; }) + 2 * (requires { x = 1; }) + 4 * (requires { x += 1; }) + 8 * (requires(const T y) { y = 1; }) + 16 * (requires(T &y) { --y; }); }
struct M { mutable int m; int n; }; template <class T> int q(const T &x) { return (requires { x.m = 1; }) + 2 * (requires { x.n = 1; }) + 4 * (requires { ++x.m; }); }
int run() { volatile bool xv = 1; bool x = xv; { char r{}; r = (char)x; printf("%d\n", r); } { char r{}; r = x; printf("%d\n", r); } unsigned char u = (unsigned char)x; signed char s = static_cast<signed char>(x); char8_t c = (char8_t)x; printf("%d %d %d %d\n", u, s, c, (char)x + (char)!x); bool y = (bool)u; y = (bool)s; int i = 3; printf("%d %d %d %d\n", w(1), w(2.5), w(&i), q(M{1, 2})); printf("%d\n", y); return 0; }
}
namespace ch1 {
extern "C" int printf(const char *, ...);
int f(int) { return 1; } int f(wchar_t) { return 2; } int f(char16_t) { return 3; } int f(char32_t) { return 4; } int f(char8_t) { return 5; } int f(char) { return 6; } enum class S : long { q = 5 }; template <class T> int g(T x) { return (requires { x % 2; }) + (requires { x + 1; }) * 2 + (requires { x << 1; }) * 4 + (requires { ~x; }) * 8 + (requires { x < x; }) * 16 + (requires { !x; }) * 32 + (requires { x < 1; }) * 64 + (requires { -x; }) * 128 + (requires { x++; }) * 256 + (requires { x += 1; }) * 512 + (requires { x |= 1; }) * 1024 + (requires { *x; }) * 2048 + (requires { x ? 1 : 2; }) * 4096 + (requires { x && 1; }) * 8192 + (requires { x == 0; }) * 16384; }
enum U { u0 }; struct E {};
int run() { printf("%d %d %d %d %d %d\n", f(L'a'), f(u'a'), f(U'a'), f(u8'a'), f('a'), f('ab')); int z = 0; printf("%d %d %d %d %d %d\n", g(1), g(1.5), g(S::q), g(u0), g(&z), g(true)); printf("%d %d\n", g(E{}), g(L'c')); return 0; }
}
namespace el1 {
extern "C" int printf(const char *, ...);
struct A { int x; A(int a = 4) : x(a) {} }; struct O { static int f(A) { return 1; } static int f(...) { return 5; } static int g(const char *) { return 1; } static int g(...) { return 6; } };
template <class O> void c() { if constexpr (requires { O::f({1, 2}); }) printf("a\n"); else printf("b\n"); if constexpr (requires { O::g({1, 2}); }) printf("a\n"); else printf("b\n"); printf("%d\n", O::f({1})); }
int run() { c<O>(); return 0; }
}
namespace ic1 {
extern "C" int printf(const char *, ...);
struct A { int a; }; struct B : A { int b; }; struct C { int c; C(A x) : c(x.a) {} }; static int fp(int q) { return q; }
struct O { static int f(const void *) { return 1; } static int f(char) { return 2; } static int f(bool) { return 3; }
 static int g(const int (&)[3]) { return 1; } static int g(char) { return 2; } static int h(const volatile int &) { return 1; } static int h(unsigned char) { return 2; } template <class T> static int h(const T &) { return 50; }
 static int k(A) { return 1; } static int k(C) { return 2; } static int m(void *) { return 1; } static int n(const int *) { return 1; } static int n(const volatile int *) { return 2; } static int o(const int &) { return 1; } static int o(volatile int &) { return 2; } static int p(int (&&)[2]) { return 1; } static int q(int (&)[2]) { return 1; } static int r(const volatile int &) { return 1; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { B b{{1}, 2}; A a{3}; const A ca{4}; volatile I v = 5; const volatile I cv = 6; const I ci = 7; volatile I *pv = &v; auto l = [](int q) { return q; };
 T(f(+fp)); T(f(fp)); T(f(l)); T(f(&i)); T(g({1, 2})); T(g({1})); T(g({1, 2, 3, 4})); T(h(true)); T(h(0)); T(h(i)); T(h((I &&)i)); T(h(v)); printf("\n");
 T(k({b})); T(k({a})); T(k({ca})); T(k({3})); T(k(b)); T(m(+fp)); T(m(l)); T(m(&i)); T(m(&ci)); T(m(pv)); T(n(&i)); T(n(pv)); T(n(&cv)); T(o(i)); T(o(v)); T(o(ci)); T(o(cv)); T(o(1)); T(p({1, 2})); T(q({1, 2})); T(r(3)); T(r(v)); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace sl9 {
extern "C" int printf(const char *, ...);
struct B { int b; operator int() const { return b; } }; struct N { int n; }; enum class S { a, b };
struct O { static int f(int &&) { return 1; } static int f(unsigned long) { return 2; } static int g(const int &) { return 1; } static int g(long) { return 2; } static int h(int &) { return 1; } static int h(const char *) { return 2; } static int k(char) { return 1; } static int k(double) { return 2; } static int m(S) { return 1; } static int m(int) { return 2; } static int n(int) { return 1; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { B b{4}; N n{5}; S s = S::b; const I ci = 6;
 T(f({b})); T(f({i})); T(f({3})); T(f({3ul})); T(f({n})); T(g({i})); T(g({3})); T(g({3l})); T(h({i})); T(h({ci})); T(h({"ab"})); T(h({0})); T(h({nullptr})); T(k({'c'})); T(k({1.5})); T(k({1.5f})); T(k({1})); T(m({s})); T(m({1})); T(m({})); T(n({})); T(n({n})); T(n({&i})); T(n({{1}})); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace uc1 {
extern "C" int printf(const char *, ...);
struct A { operator int() const { return 1; } }; struct B { operator short() { return 2; } operator const char *() const { return "x"; } }; struct D : A {}; struct P { operator D *() { static D d; return &d; } };
int f(unsigned long long) { return 1; } int f(int) { return 2; } int f(long) { return 3; } int f(const char *) { return 4; } int g(long) { return 5; } int g(double) { return 6; } int h(int) { return 7; } int h(const long &) { return 8; } int k(void *) { return 9; } int k(A *) { return 10; } int k(bool) { return 11; }
template <class T> concept G = requires(T x) { g(x); };
int run() { A a; D d; P p; B b; printf("%d %d %d %d %d %d\n", f(a), f(d), h(a), k(p), (int)G<A>, h(b)); return 0; }
}
namespace cv1 {
extern "C" int printf(const char *, ...);
struct B { int x = 3; int y = 4; operator int() const { return 60; } }; template <class T> int sz(T) { return sizeof(T); }
int run() { int i = 1; auto b = ((void)i, B()); using T = decltype((void)i, B()); B c; (i, c).x = 9; printf("%d %d %d %d\n", b.y, (int)sizeof(T), sz((i, c)), c.x); return 0; }
}
int main() {
  try { printf("rq2\n"); rq2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rq3\n"); rq3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("fc1\n"); fc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bc1\n"); bc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ch1\n"); ch1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("el1\n"); el1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ic1\n"); ic1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("sl9\n"); sl9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("uc1\n"); uc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cv1\n"); cv1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
