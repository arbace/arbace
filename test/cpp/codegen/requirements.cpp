// cpp-diff-1223: what a built-in operator, a conversion and a braced list do not take makes a requirement false; the ranking of what they take
#include <initializer_list>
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
namespace cr1 {
extern "C" int printf(const char *, ...);
enum class S { a, b }; struct X { operator int() const { return 4; } }; struct Y { operator S() const { return S::b; } }; struct Z { operator const char *() const { return "z"; } }; struct R { int v = 5; operator int &() { return v; } }; struct D { operator double() const { return 1.5; } };
int f(const int &) { return 1; } int f(int &&) { return 2; } int g(const S &) { return 1; } int g(S &&) { return 2; } int h(const char *const &) { return 1; } int h(const char *&&) { return 2; } int k(const int &&) { return 1; } int k(int &&) { return 2; } int m(int) { return 1; } int m(long) { return 2; } int n(const long &) { return 1; } int n(int &&) { return 2; } int o(int &) { return 1; } int o(const int &) { return 2; }
struct V { int c = 0; void push(const int &) { c += 1; } void push(int &&) { c += 10; } };
#define T(e) if constexpr (requires { e; }) printf("%d ", e); else printf("- ")
template <class X, class R> void run() { T(f(X())); T(k(X())); T(m(X())); T(n(X())); T(o(R())); R r; T(o(r)); T(f(r)); printf("\n"); }
int run() { printf("%d %d %d %d %d %d\n", f(X()), g(Y()), h(Z()), m(X()), n(X()), f(D())); X x; V v; v.push(x); v.push(X()); printf("%d\n", v.c); run<X, R>(); return 0; }
#undef T
}
namespace cr3 {
extern "C" int printf(const char *, ...);
int f0(int* const&) { return 1; } int f0(const int* const&) { return 2; } int g0() { int i = 0; int* p = &i; const int* c = &i; return f0(p) * 100 + f0(&i) * 10 + f0(c); }
struct L1 { int n = 0; L1& operator<<(char* const&) { n = n * 10 + 1; return *this; } L1& operator<<(const char* const&) { n = n * 10 + 2; return *this; } }; int g1() { char b[3] = "ab"; char* p = b; L1 l; l << b << p << "x"; return l.n; }
template<class T> int f2(T* const&) { return 1; } template<class T> int f2(const T* const&) { return 2; } int g2() { int i = 0; const int c = 0; return f2(&i) * 10 + f2(&c); }
struct V3 { int n = 0; void push(int* const& a) { n = n * 10 + 1; } void push(int*&& a) { n = n * 10 + 2; } }; int g3() { int i = 0; int* p = &i; V3 v; v.push(p); v.push(&i); v.push(nullptr); return v.n; }
struct S4 { int* p; int v; S4() : p(0), v(3) {} S4(const S4& o) : p(0), v(o.v) {} S4(S4&& o) : p(0), v(o.v) { o.v = 0; } ~S4() {} }; struct R4 { S4* r; operator S4&() const { return *r; } }; long f4() { S4 s; R4 r{&s}; S4 t = r; S4 u(r); return t.v * 100 + u.v * 10 + s.v; }
int f5(const int *const &) { return 1; } int f5(const volatile int *const &) { return 2; } int f6(const int *) { return 1; } int f6(const int *const &) { return 2; } int f7(const int *&&) { return 1; } int f7(int *&&) { return 2; } int f7(const int *const &) { return 3; }
int run() { printf("%d\n", (int)g0()); printf("%d\n", (int)g1()); printf("%d\n", (int)g2()); printf("%d\n", (int)g3()); printf("%d\n", (int)f4()); printf("%d\n", f5((int *)0)); printf("%d\n", f7((int *)0)); printf("%d\n", f7((const int *)0)); return 0; }
}
namespace lr1 {
extern "C" int printf(const char *, ...);
struct A { int x; A(int a = 4) : x(a) {} }; struct B : A { int y = 6; }; struct N { int k; N(int a, int b) : k(a + b) {} };
struct O { static int f(const B &) { return 1; } static int f(B) { return 2; } static int g(const N &) { return 1; } static int g(N) { return 2; } static int h(const B &) { return 1; } static int h(B &&) { return 2; } static int k(const N &) { return 1; } static int k(N &&) { return 2; }
  static int m(const B &) { return 1; } static int n(B &) { return 1; } static int n(const B &&) { return 2; } static int o(const B &&) { return 1; } static int o(B &&) { return 2; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class O> static void run() { T(f({1, 2})); T(g({1, 2})); T(h({1, 2})); T(k({1, 2})); T(m({1, 2})); T(n({1, 2})); T(o({1, 2})); T(h({})); T(f({})); B b; T(h({b})); T(h(b)); T(f(b)); T(f({b})); printf("\n"); }
int run() { run<O>(); return 0; }
#undef T
}
namespace em1 {
extern "C" int printf(const char *, ...);
struct A { int x; A(int a = 4) : x(a) {} }; struct C { C(const A &) {} C(const char *) {} }; struct I { I(std::initializer_list<int>) {} I(int) {} }; struct D { D() {} D(int) {} }; struct V { template <class... T> V(T...) {} }; struct H : C { using C::C; }; struct J : D { using D::D; }; struct G { int k = 3; }; class M { int k; public: int g() { return k; } }; struct N { N() = delete; N(int) {} }; struct R { int &r; }; struct K { C c; }; struct L { D d; int e; };
struct O { static int a(A &&) { return 1; } static int a(C) { return 2; } static int b(C) { return 1; } static int c(const I &) { return 1; } static int d(D) { return 1; } static int e(V) { return 1; } static int f(H) { return 1; } static int g(J) { return 1; } static int h(G) { return 1; } static int i(M) { return 1; } static int j(C) { return 1; } static int j(int) { return 2; } static int l(L) { return 1; } static int m(const C &) { return 1; } static int m(...) { return 2; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class O> static void run() { T(a({})); T(b({})); T(c({})); T(d({})); T(e({})); T(f({})); T(g({})); T(h({})); T(i({})); T(j({})); T(l({})); T(m({})); printf("\n"); }
int run() { run<O>(); return 0; }
#undef T
}
namespace cr2 {
extern "C" int printf(const char *, ...);
struct X0 { operator int() const { return 4; } }; int f0(const int&) { return 1; } int f0(int&&) { return 2; }
struct X1 { operator int() const { return 4; } }; int f1(const long&) { return 1; } int f1(int&&) { return 2; }
template<class T> struct V2 { long s = 0; void push_back(const T& v) { s = s * 10 + v; } void push_back(T&& v) { s = s * 100 + v; } }; template<class T> struct At2 { T v; operator T() const { return v; } }; long g2() { V2<int> v; At2<int> a{3}; v.push_back(a); v.push_back(4); int i = 5; v.push_back(i); return v.s; }
struct S3 { int k; S3(const char*) : k(1) {} }; struct Y3 { operator S3() const { return "a"; } }; int f3(const S3&) { return 1; } int f3(S3&&) { return 2; } long g3() { Y3 y; return f3(y) * 10 + f3("b"); }
enum class E4 { a, b }; struct Y4 { operator E4() const { return E4::b; } }; int f4(const E4&) { return 1; } int f4(E4&&) { return 2; }
struct Y5 { operator const char*() const { return "a"; } }; int f5(const char* const&) { return 1; } int f5(const char*&&) { return 2; }
struct Y6 { bool v; operator bool() const { return v; } }; struct V6 { int n = 0; void push_back(const bool& b) { n += 1 + b; } void push_back(bool&& b) { n += 10 + b; } }; int g6() { V6 v; v.push_back(Y6{true}); return v.n; }
int run() { printf("%d\n", (int)f0(X0())); printf("%d\n", (int)f1(X1())); printf("%d\n", (int)g2()); printf("%d\n", (int)g3()); printf("%d\n", (int)f4(Y4())); printf("%d\n", (int)f5(Y5())); printf("%d\n", (int)g6()); return 0; }
}
namespace se1 {
extern "C" int printf(const char *, ...);
enum class S : int { a, b }; enum U { u0, u1 }; struct P { int a; };
struct O { static int g(const int (&)[3]) { return 1; } static int h(const S (&)[2]) { return 2; } static int k(const long (&)[2]) { return 3; } static int m(const P (&)[2]) { return 4; } static int n(int) { return 5; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { S s = S::a; T(g({S::a, S::b, S::a})); T(g({s, s})); T(g({s})); T(g({u0, u1, u0})); T(g({1, S::a})); T(g({nullptr})); T(g({&i})); T(h({S::a})); T(h({1})); T(h({u0})); T(k({1, 2})); T(k({s, s})); T(m({{1}, {2}})); T(m({{s}, {2}})); T(m({1, 2})); T(m({P{1}})); T(m({s})); T(n({s})); T(n(s)); T(n({u1})); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace se2 {
extern "C" int printf(const char *, ...);
enum class S : int { a, b }; enum class Q { q }; enum U { u0, u1 }; struct P { int a; }; struct E { S s; }; struct F { U u; };
#define T(e) printf("%d ", (int)(requires { e; }))
template <class I, class S, class U, class Q, class P, class E, class F> static void run(I i, S s, U u, Q q) { T(P{s}); T(P{u}); T(P(s)); T(E{s}); T(E{i}); T(E{1}); T(E{q}); T(F{u}); T(F{i}); T(I(s)); T((I)s); T(I{s}); T(static_cast<I>(s)); T(S(i)); T(S{i}); T(S{1}); T(U(i)); T(new I(s)); T(i = s); T(i = u); T(s = i); T(s = S(1)); T(u = i); T(i += u); T(i += s); T(s == S::a); T(s == q); T(u == u1); T((bool)s); T(!s); T(s ? 1 : 2); T((double)s); T(double{u}); T(i ? s : S::b); T(i ? s : 1); T(i ? u : 1); T(s < S::b); printf("\n"); }
int run() { run<int, S, U, Q, P, E, F>(3, S::a, u1, Q::q); return 0; }
#undef T
}
namespace ag4 {
extern "C" int printf(const char *, ...);
struct A { int x; A(int a = 4) : x(a) {} }; struct Ae { int x; explicit Ae(int a = 4) : x(a) {} }; struct An { int x; An(int a) : x(a) {} }; struct C { int x; C(int a, int b) : x(a + b) {} }; struct P { int a; };
struct B1 : A { int y = 6; }; struct B2 : Ae { int y = 6; }; struct B3 { An n; int y = 1; }; struct B4 { P p; int y; }; struct B5 { int a[2]; int b; }; struct B6 { int a; explicit operator int() const { return 1; } }; struct B7 { int &r; int k; }; struct B8 { private: int p; public: int q; };
struct O { static int a(B1) { return 1; } static int b(B2) { return 2; } static int c(B3) { return 3; } static int d(B4) { return 4; } static int e(B5) { return 5; } static int f(B6) { return 6; } static int g(B7) { return 7; } static int h(B8) { return 8; } static int k(C) { return 9; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { T(a({})); T(a({1})); T(a({1, 2})); T(a({1, 2, 3})); T(a({{1}, 2})); T(a({&i})); T(b({})); T(b({1})); T(b({1, 2})); T(b({{}, 2})); T(c({})); T(c({1})); T(c({1, 2})); T(c({{1}})); T(d({})); T(d({1, 2})); T(d({{1}, 2})); T(d({1, 2, 3})); T(e({1, 2, 3})); T(e({{1, 2}, 3})); T(e({1, 2, 3, 4})); T(e({{1, 2, 3}, 3})); T(f({1})); T(f({&i})); T(f({1, 2})); T(g({i, 1})); T(g({1, 1})); T(h({})); T(h({1})); T(k({1, 2})); T(k({1})); T(k({1, &i})); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace am3 {
extern "C" int printf(const char *, ...);
struct B { operator int() const { return 60; } operator double() const { return 2.5; } }; struct D { operator int() const { return 1; } operator int *() const { return nullptr; } }; struct E { operator char() const { return 1; } operator short() { return 2; } };
struct O { static int a(int) { return 1; } static int a(unsigned char) { return 2; } static int b(unsigned char) { return 1; } static int c(double) { return 1; } static int c(const char *) { return 2; } static int d(bool) { return 1; } static int e(int) { return 1; } static int f(long) { return 1; } static int f(...) { return 2; } static int g(double) { return 1; } static int g(float) { return 2; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { B b; D d; E e; const E ce; T(a(b)); T(a({b})); T(b(b)); T(c(b)); T(c({b})); T(d(b)); T(d(d)); T(e(b)); T(e(d)); T(e(e)); T(e(ce)); T(f(b)); T(f(d)); T(f(ce)); T(g(b)); T(g(d)); T(a(d)); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace il5 {
struct C { C(double) {} }; struct L { int n; L(std::initializer_list<int> l) : n(100 + l.size()) {} L(int) : n(1) {} L() : n(2) {} L(const L &o) : n(o.n + 1000) {} };
struct O { static int f(int) { return 1; } static int f(std::initializer_list<int>) { return 2; } static int f(C) { return 3; } static int g(const int (&)[3]) { return 1; } static int g(std::initializer_list<int>) { return 2; } static int h(const std::initializer_list<int> &) { return 1; } static int h(double) { return 2; } static int h(int &&) { return 3; } static int k(std::initializer_list<long>) { return 1; } static int k(std::initializer_list<int>) { return 2; } static int k(int) { return 3; } static int m(L x) { return x.n; } static int m(int) { return 5; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { T(f({})); T(f({1})); T(f({1, 2})); T(f({2.5})); T(f({i})); T(f(3)); T(g({})); T(g({1, 2, 3})); T(h({})); T(h({1})); T(h({i, i})); T(k({})); T(k({1})); T(k({1l})); T(k({i, 2})); T(m({})); T(m({1})); T(m({1, 2})); printf("\n"); L a{}, b{1}, c({}), d{{}}, e = {3, 4}; printf("%d %d %d %d %d\n", a.n, b.n, c.n, d.n, e.n); }
int run() { run<int, O>(3); return 0; }
#undef T
}
namespace ov8 {
extern "C" int printf(const char *, ...);
#define L(f) [](auto &&x) { if constexpr (requires { f(x); }) return f(x); else return -1; }
template <class T> int oa(T) { return 1; } template <class T> int oa(const T *) { return 3; } template <class T, int N> int oa(T (&)[N]) { return 100 + N; }
template <class T> int ob(T) { return 1; } template <class T, int N> int ob(T (&)[N]) { return 100 + N; } static int ob(double) { return 8; } template <> int ob<int>(int) { return 7; }
template <class T, int N, class U = T> struct A { T a[N]; }; template <class T, int N> int oc(T (&)[N]) { return 100 + N; } template <class T> int oc(T) { return 1; } template <template <class, int, class> class Q, class T, int N, class U> int oc(const Q<T, N, U> &) { return 300 + N; }
int run() { int arr[5] = {1}; const int ca[3] = {2}; printf("%d ", L(oa)(ca)); printf("%d ", L(oa)(arr)); printf("%d %d ", L(ob)(arr), L(ob)(ca)); printf("%d %d ", L(oc)(arr), L(oc)(ca)); printf("%d %d\n", oc(A<int, 3>{}), L(oc)(A<int, 4>{})); return 0; }
#undef L
}
namespace ov9 {
extern "C" int printf(const char *, ...);
template <class T> int ov(T) { return 1; } template <class T, int N> int ov(T (&)[N]) { return 100 + N; }
template <class T> int ow(T) { return 1; } template <class T> int ow(T *) { return 2; } template <class T, int N> int ow(T (&)[N]) { return 100 + N; } template <class T, class... R> int ow(T, R...) { return 200 + sizeof...(R); }
template <class T> int ox(T) { return 1; } template <class T, int N> int ox(T (&)[N]) { return 100 + N; } template <class T> requires (sizeof(T) == 1) int ox(T) { return 10; } template <class T, class... R> int ox(T, R...) { return 200 + sizeof...(R); }
template <class F, class A> static int call(F f, A &&a) { return f(a); }
int run() { int arr[5] = {1}; const int ca[3] = {2}; printf("%d %d\n", ov(arr), ov(ca));
#define L(f) [](auto &&x) { if constexpr (requires { f(x); }) return f(x); else return -1; }
 printf("%d %d %d %d %d\n", L(ov)(arr), L(ov)(ca), L(ox)(arr), L(ox)(ca), L(ox)("ab")); printf("%d %d\n", L(ow)(arr), L(ow)(ca)); return 0; }
#undef L
}
namespace nw7 {
extern "C" int printf(const char *, ...);
struct A { int x; char c; }; struct D { double d; D(double v) : d(v) {} operator double() const { return d; } };
#define T(e) printf("%d ", (int)(requires { e; }))
template <class I> static void run(I i, auto d, unsigned u, char c) { const I k = 5; const I big = 300; constexpr double cd = 2.0; T(I{i}); T(I{d}); T(I{2.0}); T(double{i}); T(double{k}); T(float{1.5}); T(char{i}); T(char{k}); T(char{big}); T(I{u}); T(I{c}); T(unsigned{i}); T(unsigned{k}); T((A{i, c})); T((A{1, i})); T((A{1, 65})); T((A{.x = d})); T(D{i}); T(D{1}); T(I{D(1)}); T(bool{i}); T(bool{&i}); T(new I(d)); T((A{i})); T(I(d)); T((float{cd})); printf("\n"); }
int run() { run<int>(3, 2.5, 4, 'c'); return 0; }
#undef T
}
namespace rk7 {
extern "C" int printf(const char *, ...);
struct O { static int a(int *) { return 1; } static int a(const int *const &) { return 2; } static int b(int *const &) { return 1; } static int b(const int *) { return 2; } static int c(int *&&) { return 1; } static int c(const int *) { return 2; } static int d(const int *) { return 1; } static int d(int (&)[2]) { return 2; } static int e(const int *) { return 1; } static int e(const int (&)[2]) { return 2; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { I *p = &i; const I *q = p; I ar[2] = {1, 2}; const I ca[2] = {3, 4}; T(a(p)); T(a(q)); T(a(&i)); T(b(p)); T(b(&i)); T(b(q)); T(c(p)); T(c(&i)); T(d(ar)); T(d(ca)); T(e(ar)); T(e(ca)); printf("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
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
struct V { int a; }; struct O { static int vv(const volatile int &) { return 1; } static int vv(short) { return 2; } static int vc(const volatile V &) { return 1; } static int f(int &&) { return 1; } static int f(unsigned long) { return 2; } static int g(const int &) { return 1; } static int g(long) { return 2; } static int h(int &) { return 1; } static int h(const char *) { return 2; } static int k(char) { return 1; } static int k(double) { return 2; } static int m(S) { return 1; } static int m(int) { return 2; } static int n(int) { return 1; } };
#define T(e) if constexpr (requires { O::e; }) printf("%d ", O::e); else printf("- ")
template <class I, class O> static void run(I i) { B b{4}; N n{5}; S s = S::b; const I ci = 6;
 T(f({b})); T(f({i})); T(f({3})); T(f({3ul})); T(f({n})); T(g({i})); T(g({3})); T(g({3l})); T(h({i})); T(h({ci})); T(h({"ab"})); T(h({0})); T(h({nullptr})); T(vv({})); T(vv({1})); T(vc({})); T(k({'c'})); T(k({1.5})); T(k({1.5f})); T(k({1})); T(m({s})); T(m({1})); T(m({})); T(n({})); T(n({n})); T(n({&i})); T(n({{1}})); printf("\n"); }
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
  try { printf("cr1\n"); cr1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cr3\n"); cr3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("lr1\n"); lr1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("em1\n"); em1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cr2\n"); cr2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("se1\n"); se1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("se2\n"); se2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ag4\n"); ag4::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("am3\n"); am3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("il5\n"); il5::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ov8\n"); ov8::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ov9\n"); ov9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("nw7\n"); nw7::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rk7\n"); rk7::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("fc1\n"); fc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bc1\n"); bc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ch1\n"); ch1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("el1\n"); el1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ic1\n"); ic1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("sl9\n"); sl9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("uc1\n"); uc1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cv1\n"); cv1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
