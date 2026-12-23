// cpp-diff-1223: an assignment's right operand before its left, built-in and overloaded; overloaded operators & , ->*; a member pointer cast to a base's; wchar_t and char32_t promoted
#include <initializer_list>
#include <cstdio>
namespace da1 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
struct P { int n; P *operator&() { printf("& "); return this; } P *operator->() { return this; } };
int run() { P p{3}; (&p)->n = 4; P *q = &p; printf("%d %d\n", p.n, q->n); return 0; }
}
namespace da2 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
struct R { int x; int operator->*(int a) { return x + a; } R &operator[](int a) { x += a; return *this; } R &operator+=(int a) { x += a; return *this; } int operator()(int a) { return x * a; } };
R g{1}; R &r(int a) { printf("r%d ", a); return g; } int ga[8]; int &ir(int a) { printf("i%d ", a); return ga[a & 7]; }
typedef int (*F)(int); F fp(int a) { printf("f%d ", a); return o; }
int run() { int a = r(o(3))->*o(5); int b = r(o(1))[o(2)].x; ir(ir(7)) = r(0).x; ir(o(7)) ^= r(2).x; r(4)[ir(3)] += o(6); printf("%d %d %d\n", a, b, r(o(1))(o(2)));
 ir(ir(1)) = fp(ir(2))(ir(3)); (void)(ir(ir(5)) += r(4).x & 15); (r(1) = r(o(2))).x += o(3); printf("%d\n", ir(4) || r(1).x); return 0; }
}
namespace cm1 {
extern "C" int printf(const char *, ...);
struct K { int v; K(int a) : v(a) { printf("K%d ", v); } K(const K &o) : v(o.v) { printf("C%d ", v); } K(K &&o) : v(o.v) { o.v = -1; printf("M%d ", v); } ~K() { printf("~%d ", v); v = 9999; } K &operator=(const K &o) { v = o.v; printf("=%d ", v); return *this; } int g(int a) const { return v * 10 + a; } };
static int o(int x) { printf("o%d ", x); return x; }
struct C { int x; C &operator,(int a) { x = x * 10 + a; return *this; } }; enum E { A, B }; int operator&(E e) { return 7; } struct Q { int v; }; int operator,(Q q, Q r) { return q.v - r.v; }
int run() { C c{1}; (c, 2, o(3)); E e = B; int k = &e; int z = (Q{5}, Q{3}); Q q = (o(1), Q{4}); (void)(q, o(2)); printf("%d %d %d %d\n", c.x, k, z, q.v); int i = 3; i += i++; i -= (i = 2); int j = 1; (j += 2) *= j += 1; printf("%d %d\n", i, j); return 0; }
}
namespace or2 {
extern "C" int printf(const char *, ...);
struct S { int x; int operator->*(int a) const { return x - a; } S *operator->() { return this; } S &operator<<(int a) { x = x * 3 + a; return *this; } int operator[](int a) const { return x + a; } int operator()(int a) const { return x * a; } };
int run() { S s{4}; printf("%d\n", s->*1); printf("%d\n", s->x); printf("%d %d\n", s[1], s(2)); s << 1 << 2; printf("%d\n", s.x); return 0; }
}
namespace mp1 {
extern "C" int printf(const char *, ...);
struct A { int a; int g(int x) const { return a + x; } }; struct P { int p; }; struct B : P, A { int b; int h(int x) const { return b + x; } };
int run() { B b; b.a = 1; b.b = 2; b.p = 9; const A &r = b; int (A::*pa)(int) const = &A::g; int (B::*pb)(int) const = pa; printf("%d %d\n", (b.*pb)(1), (r.*static_cast<int (A::*)(int) const>(pb))(5)); int A::*da = &A::a; int B::*db = da; printf("%d %d\n", b.*db, r.*static_cast<int A::*>(db)); return 0; }
}
namespace pr1 {
extern "C" int printf(const char *, ...);
static int f(int) { return 1; } static int f(unsigned) { return 2; } static int f(long) { return 3; } static int f(wchar_t) { return 4; } static int f(char32_t) { return 5; } static int g(int) { return 1; } static int g(long) { return 3; } static int g(unsigned) { return 2; }
int run() { wchar_t w = L'a'; char32_t u = U'b'; printf("%d %d %d %d %d\n", f(w), f(+w), f(w & 1), f(~u), f(u | u)); printf("%d %d %d %d\n", g(w), g(u), g(u'c'), f(w ? w : 'c')); printf("%d %d\n", f(-w), f(w << 1)); return 0; }
}
int main() {
  try { printf("da1\n"); da1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("da2\n"); da2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cm1\n"); cm1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("or2\n"); or2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("mp1\n"); mp1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("pr1\n"); pr1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
