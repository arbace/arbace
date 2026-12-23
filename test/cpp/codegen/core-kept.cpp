// The kept programs of cpp-diff on the core's own roads (doc/core/SPEC.md, "Random C++ programs"): small ones, each of a class the
// random programs showed (cpp-diff-1223), of no exception, virtual function or library but write (printf's closure is six hundred functions to emit), so no C++ runtime. The
// core runs the module this gives, test/core/kernel/cpp-diff-kept.ll (bin/core-kernel cpp-diff --record). Their answers
// test/core/kernel/cpp-diff-kept.gxx, g++ 15.2.0's at its pin (-std=c++23), -O0 and -O2 alike.
extern "C" long write(int, const void *, __SIZE_TYPE__);
static void out(const char *f, ...) { // %d, %x (of 64 bits) and %f (two decimals, of a number not negative)
  char b[256]; int n = 0; __builtin_va_list ap; __builtin_va_start(ap, f);
  auto num = [&](unsigned long long v, unsigned base, int least) { char d[24]; int k = 0; do d[k++] = "0123456789abcdef"[v % base]; while ((v /= base) || k < least); while (k) b[n++] = d[--k]; };
  for (; *f; f++) {
    if (*f != '%') { b[n++] = *f; continue; }
    switch (*++f) {
      case 'd': { long long v = __builtin_va_arg(ap, int); if (v < 0) { b[n++] = '-'; v = -v; } num(v, 10, 1); break; }
      case 'x': num(__builtin_va_arg(ap, unsigned long long), 16, 1); break;
      case 'f': { unsigned long long v = __builtin_va_arg(ap, double) * 100 + 0.5; num(v / 100, 10, 1); b[n++] = '.'; num(v % 100, 10, 2); }
    }
  }
  __builtin_va_end(ap); write(1, b, n);
}
namespace bf1 {
int run() { volatile bool v = 1; bool b = v; int i = 7; { bool r = 0; r = b; out("%d\n", r); } { bool r = false; r |= b; r ^= 1; out("%d\n", r); } { int r = i; r = b; out("%d\n", r); } { struct { bool b : 1; unsigned u : 3; } s{b, 5}; bool x = s.b; s.b = !b; out("%d %d %d\n", x, s.b, s.u); } { bool r = 0; r = i; out("%d\n", r); } { bool r = (b, b); bool q = b ? b : v; r = q = b; out("%d %d\n", r, q); } return 0; }
}
namespace dg1 {
struct K { int v; K() : v(-1) {} explicit K(int a) : v(a) {} }; struct A { int x; int y = 5; K o = K(1); int z = x * 2 + y; }; struct B { int a = 3; int b; A c{.x = 4, .z = 1}; };
int run() { A a{.x = 2, .z = 1}; A b{.x = 1}; A c{.y = 7}; B d{.b = 2}; out("%d %d %d %d | %d %d %d %d | %d %d %d %d | %d %d %d %d %d\n", a.x, a.y, a.o.v, a.z, b.x, b.y, b.o.v, b.z, c.x, c.y, c.o.v, c.z, d.a, d.b, d.c.y, d.c.o.v, d.c.z); return 0; }
}
namespace bi2 {
struct P { int a; short b[2]; }; struct C { int g; C(int a) : g(a) {} C(const C &o) : g(o.g + 1) {} }; struct Q { C c; C d[2]; };
int run() { P p{1, {2, 3}}; auto [a, b] = p; a = 4; out("%d %d %d %d\n", a, b[1], p.a, (int)sizeof b); Q q{C(1), {C(2), C(3)}}; auto [c, d] = q; out("%d %d\n", c.g, d[1].g); return 0; }
}
namespace op5 {
struct N { int a; }; constexpr N operator""_n(unsigned long long x) { return {(int)x}; } constexpr int operator""_s(const char *s, __SIZE_TYPE__ n) { return n ? s[0] * 4 + (int)n : -1; } template <char... C> constexpr int operator""_c() { return (0 + ... + (C - '0')); }
int run() { out("%d %d %d %d\n", (5_n).a, "ab"_s, ""_s, 4321_c); return 0; }
}
namespace op6 {
struct N { int a; N operator-() const { return {-a}; } N operator++(int) { N r = *this; a += 2; return r; } friend N operator+(N x, const N &y) { x.a += y.a; return x; } };
struct P { N n; N *operator->() { return &n; } N &operator*() { return n; } P *operator&() { return this; } }; struct Q { P p; P &operator->() { return p; } };
int run() { N a{1}, b{2}; a = b++; a = b + -a; out("%d %d\n", a.a, b.a); P p{a}; Q q{P{b}}; p->a = 3; out("%d\n", q->a + (*p).a); (&p)->n.a = 4; out("%d\n", p.n.a); return 0; }
}
namespace mp1 {
struct A { int a; int g(int x) const { return a + x; } }; struct P { int p; }; struct B : P, A { int b; int h(int x) const { return b + x; } };
int run() { B b; b.a = 1; b.b = 2; b.p = 9; const A &r = b; int (A::*pa)(int) const = &A::g; int (B::*pb)(int) const = pa; out("%d %d\n", (b.*pb)(1), (r.*static_cast<int (A::*)(int) const>(pb))(5)); int A::*da = &A::a; int B::*db = da; out("%d %d\n", b.*db, r.*static_cast<int A::*>(db)); return 0; }
}
namespace bc9 {
struct P { int a; double b; int c[2]; }; struct C { int v; C(int x) : v(x) {} C(const C &o) : v(o.v + 1) {} }; struct Q { C c; int n; };
int run() { P p{1, 2.5, {3, 4}}; auto [a, b, c] = p; auto &[d, e, f] = p; Q q{C(5), 6}; auto &[x, n] = q; int ar[2] = {7, 8}; auto [u, w] = ar;
 auto l = [a, b, c, &d, x, n](int k) mutable { a += k; d += k; c[1]++; return a + (int)b + c[1] + d + x.v + n; }; auto m = [=] { return a + d + x.v + u; }; auto g = [&] { w++; e = 9; return n + w; };
 p.a = 40; int r = l(2); out("%d ", r); r = l(3); out("%d ", r); out("%d ", m()); r = g(); out("%d %d %d %d\n", r, p.a, (int)p.b, w); return 0; }
}
namespace pk9 {
struct C { int v; C(int x) : v(x) {} C(const C &o) : v(o.v + 1) {} };
static int val(const C &c) { return c.v; } static int val(int x) { return x; }
template <class... T> static int f(T... x) { auto l = [x...](int k) { return (k + ... + val(x)); }; auto r = [&x...] { ((x = x), ...); return (0 + ... + val(x)); }; auto a = [=] { return (1 + ... + val(x)); }; auto s = [&, x...]() mutable { return sizeof...(x) + sizeof...(T); }; auto h = [k = 3, x...](auto g) { return (k + ... + g(val(x))); }; return l(1) * 1000 + r() * 100 + a() * 10 + s() + h([](int q) { return q * 2; }); }
int run() { out("%d %d %d\n", f(), f(1, C(2)), f(3, 4, C(5))); return 0; }
}
namespace bd3 {
template <class T> struct id { static constexpr int v = 1; }; template <class T, int N> struct id<T[N]> { static constexpr int v = N * 100 + id<T>::v; };
template <class T> struct sz { static constexpr auto v = 0; }; template <class T, unsigned char N> struct sz<T[N]> { static constexpr auto v = N; static int f() { return sizeof(N) * 10 + (N - 6 < 0); } };
int run() { out("%d %d %d %d %d %d\n", id<int[5]>::v, id<int[3][4]>::v, (int)sizeof(sz<char[5]>::v), sz<char[5]>::f(), 1, 2); return 0; }
}
namespace va2 {
struct F { double x, y; }; struct G { float a, b; }; struct L { long x, y; }; struct M { double d; long l; };
static double f(int a, int b, int c, int d, int e, int g, int h, F x, G y, M m, L l, double z) { return a + b + c + d + e + g + h + x.x * 10 + x.y * 100 + y.a * 1000 + y.b + m.d + m.l + l.x + l.y + z; }
static double k(double a, double b, double c, double d, double e, double g, double h, double i, double j, L l, F x, M m, int q) { return a + b + c + d + e + g + h + i + j + l.x * 10 + l.y * 100 + x.x + x.y + m.d + m.l * 1000 + q; }
int run() { double (*volatile p)(int, int, int, int, int, int, int, F, G, M, L, double) = f; double (*volatile q)(double, double, double, double, double, double, double, double, double, L, F, M, int) = k; out("%f %f\n", p(1, 2, 3, 4, 5, 6, 7, F{1.5, 2.5}, G{3.5f, 4.5f}, M{5.5, 6}, L{7, 8}, 9.5), q(1, 2, 3, 4, 5, 6, 7, 8, 9, L{1, 2}, F{3.5, 4.5}, M{5.5, 6}, 7)); return 0; }
}
namespace cv1 {
struct B { int x = 3; int y = 4; operator int() const { return 60; } }; template <class T> int sz(T) { return sizeof(T); }
int run() { int i = 1; auto b = ((void)i, B()); using T = decltype((void)i, B()); B c; (i, c).x = 9; out("%d %d %d %d\n", b.y, (int)sizeof(T), sz((i, c)), c.x); return 0; }
}
namespace uc1 {
struct A { operator int() const { return 1; } }; struct B { operator short() { return 2; } operator const char *() const { return "x"; } }; struct D : A {}; struct P { operator D *() { static D d; return &d; } };
int f(unsigned long long) { return 1; } int f(int) { return 2; } int f(long) { return 3; } int f(const char *) { return 4; } int g(long) { return 5; } int g(double) { return 6; } int h(int) { return 7; } int h(const long &) { return 8; } int k(void *) { return 9; } int k(A *) { return 10; } int k(bool) { return 11; }
template <class T> concept G = requires(T x) { g(x); };
int run() { A a; D d; P p; B b; out("%d %d %d %d %d %d\n", f(a), f(d), h(a), k(p), (int)G<A>, h(b)); return 0; }
}
namespace cm2 {
template <class T> static int v1(T x) { return (int)x; } template <class... T> static int fo(T... x) { int n = 0; ((n = (n * 3 + v1(x)) & 0xfff), ...); return (n + ... + (int)x) + (... && (x > 0)) + (int)sizeof...(T); }
template <class... T> static int fo2(T... x) { int n = 0; ((n = n * 3 + x), ...); return n; } template <class T, class U> static int c2(T a, U b) { return (a = b, a + 1); }
int run() { out("%d %d %d\n", fo(1, 2, 3), fo2(1, 2, 3), c2(1, 2)); return 0; }
}
namespace tt1 {
template <class T, int N = 2, class U = T> struct A {}; template <class T, class U = int> struct B {}; template <int N> struct C {}; template <class... T> struct D {}; template <class T> struct E1 {}; template <class T, int N> struct F {};
template <class T> struct id { static constexpr int v = 1; }; template <template <class...> class U, class... X> struct id<U<X...>> { static constexpr int v = 100 + sizeof...(X); }; template <template <int> class U, int N> struct id<U<N>> { static constexpr int v = 200 + N; }; template <template <class, int> class U, class T, int N> struct id<U<T, N>> { static constexpr int v = 300 + N; };
int run() { out("%d %d %d %d %d %d %d\n", id<A<int>>::v, id<B<int>>::v, id<C<5>>::v, id<D<>>::v, id<D<int, int>>::v, id<E1<int>>::v, id<F<int, 7>>::v); return 0; }
}
namespace sl2 {
struct X { long p = 77; }; struct A { int v = 5; int w = 6; }; struct D : X, A { int d = 9; }; struct H { A a; int e; };
int run() { D d; d.v = 8; A c{d}; H h{d, 4}; out("%d %d %d\n", c.v, h.a.v, h.e); return 0; }
}
namespace fc1 {
template <class T> constexpr int ti(T x) { if constexpr (requires { x % 2; }) return (int)x; else return x > -1e9 && x < 1e9 ? (int)x : 7; }
template <class T> constexpr int tj(T x) { return x > -1e9 && x < 1e9 ? (int)x : 7; }
int run() { volatile float f = 5; volatile unsigned u = -8; auto r = f * u; out("%d %d %d %d\n", ti(r), ti(r / 3), tj(r), tj(r / 3)); float g = r; int a = g > -1e9, b = g < 1e9; out("%d %d %d\n", a, b, a && b ? 1 : 2); double d = g; out("%d %d\n", d < 1e9, 1e9 > g); return 0; }
}
namespace da1 {
struct K { int v; K(int a) : v(a) { out("K%d ", v); } K(const K &o) : v(o.v) { out("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; out("M%d ", v); } ~K() { out("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; out("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { out("o%d ", x); return x; }
struct P { int n; P *operator&() { out("& "); return this; } P *operator->() { return this; } };
int run() { P p{3}; (&p)->n = 4; P *q = &p; out("%d %d\n", p.n, q->n); return 0; }
}
namespace cr1 {
enum class S { a, b }; struct X { operator int() const { return 4; } }; struct Y { operator S() const { return S::b; } }; struct Z { operator const char *() const { return "z"; } }; struct R { int v = 5; operator int &() { return v; } }; struct D { operator double() const { return 1.5; } };
int f(const int &) { return 1; } int f(int &&) { return 2; } int g(const S &) { return 1; } int g(S &&) { return 2; } int h(const char *const &) { return 1; } int h(const char *&&) { return 2; } int k(const int &&) { return 1; } int k(int &&) { return 2; } int m(int) { return 1; } int m(long) { return 2; } int n(const long &) { return 1; } int n(int &&) { return 2; } int o(int &) { return 1; } int o(const int &) { return 2; }
struct V { int c = 0; void push(const int &) { c += 1; } void push(int &&) { c += 10; } };
#define T(e) if constexpr (requires { e; }) out("%d ", e); else out("- ")
template <class X, class R> void run() { T(f(X())); T(k(X())); T(m(X())); T(n(X())); T(o(R())); R r; T(o(r)); T(f(r)); out("\n"); }
int run() { out("%d %d %d %d %d %d\n", f(X()), g(Y()), h(Z()), m(X()), n(X()), f(D())); X x; V v; v.push(x); v.push(X()); out("%d\n", v.c); run<X, R>(); return 0; }
#undef T
}
namespace cr2 {
struct X0 { operator int() const { return 4; } }; int f0(const int&) { return 1; } int f0(int&&) { return 2; }
struct X1 { operator int() const { return 4; } }; int f1(const long&) { return 1; } int f1(int&&) { return 2; }
template<class T> struct V2 { long s = 0; void push_back(const T& v) { s = s * 10 + v; } void push_back(T&& v) { s = s * 100 + v; } }; template<class T> struct At2 { T v; operator T() const { return v; } }; long g2() { V2<int> v; At2<int> a{3}; v.push_back(a); v.push_back(4); int i = 5; v.push_back(i); return v.s; }
struct S3 { int k; S3(const char*) : k(1) {} }; struct Y3 { operator S3() const { return "a"; } }; int f3(const S3&) { return 1; } int f3(S3&&) { return 2; } long g3() { Y3 y; return f3(y) * 10 + f3("b"); }
enum class E4 { a, b }; struct Y4 { operator E4() const { return E4::b; } }; int f4(const E4&) { return 1; } int f4(E4&&) { return 2; }
struct Y5 { operator const char*() const { return "a"; } }; int f5(const char* const&) { return 1; } int f5(const char*&&) { return 2; }
struct Y6 { bool v; operator bool() const { return v; } }; struct V6 { int n = 0; void push_back(const bool& b) { n += 1 + b; } void push_back(bool&& b) { n += 10 + b; } }; int g6() { V6 v; v.push_back(Y6{true}); return v.n; }
int run() { out("%d\n", (int)f0(X0())); out("%d\n", (int)f1(X1())); out("%d\n", (int)g2()); out("%d\n", (int)g3()); out("%d\n", (int)f4(Y4())); out("%d\n", (int)f5(Y5())); out("%d\n", (int)g6()); return 0; }
}
namespace se1 {
enum class S : int { a, b }; enum U { u0, u1 }; struct P { int a; };
struct O { static int g(const int (&)[3]) { return 1; } static int h(const S (&)[2]) { return 2; } static int k(const long (&)[2]) { return 3; } static int m(const P (&)[2]) { return 4; } static int n(int) { return 5; } };
#define T(e) if constexpr (requires { O::e; }) out("%d ", O::e); else out("- ")
template <class I, class O> static void run(I i) { S s = S::a; T(g({S::a, S::b, S::a})); T(g({s, s})); T(g({s})); T(g({u0, u1, u0})); T(g({1, S::a})); T(g({nullptr})); T(g({&i})); T(h({S::a})); T(h({1})); T(h({u0})); T(k({1, 2})); T(k({s, s})); T(m({{1}, {2}})); T(m({{s}, {2}})); T(m({1, 2})); T(m({P{1}})); T(m({s})); T(n({s})); T(n(s)); T(n({u1})); out("\n"); }
int run() { run<int, O>(3); return 0; }
#undef T
}
int main() {
  out("bf1\n"); bf1::run();
  out("dg1\n"); dg1::run();
  out("bi2\n"); bi2::run();
  out("op5\n"); op5::run();
  out("op6\n"); op6::run();
  out("mp1\n"); mp1::run();
  out("bc9\n"); bc9::run();
  out("pk9\n"); pk9::run();
  out("bd3\n"); bd3::run();
  out("va2\n"); va2::run();
  out("cv1\n"); cv1::run();
  out("uc1\n"); uc1::run();
  out("cm2\n"); cm2::run();
  out("tt1\n"); tt1::run();
  out("sl2\n"); sl2::run();
  out("fc1\n"); fc1::run();
  out("da1\n"); da1::run();
  out("cr1\n"); cr1::run();
  out("cr2\n"); cr2::run();
  out("se1\n"); se1::run();
  volatile unsigned long long sum = 0xcbf29ce484222325ull;
  for (int i = 0; i < 9; i++) sum = (sum ^ (unsigned)i) * 1099511628211ull;
  out("%x\n", sum);
}
