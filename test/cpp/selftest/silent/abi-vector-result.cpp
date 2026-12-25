// c-va-align-cx-1224: a vector of 32 bytes comes back by a hidden address aligned at 32, where gcc's callee writes with movaps; the address had been
// aligned at one (the last field; the output is g++ 15.2's and clang++ 23.1.5's).
#include <stdio.h>
typedef long v4l __attribute__((vector_size(32)));
typedef double v1d __attribute__((vector_size(8)));
typedef long v2l __attribute__((vector_size(16)));
static bool at(const void *p, int n) { return (unsigned long)p % n == 0; }
struct A { long k; virtual v4l f(int); virtual v2l g(int); virtual v1d h(); };
struct B { long z; virtual v4l f(int); virtual ~B() {} };
struct C : A, B { v4l f(int) override; v2l g(int) override; };
v4l A::f(int i) { return (v4l){k, i, 0, 1}; } v4l B::f(int i) { return (v4l){z, i, 0, 2}; } v4l C::f(int i) { return (v4l){k, z, i, 3}; }
v2l A::g(int i) { return (v2l){k, i}; } v2l C::g(int i) { return (v2l){i, k}; } v1d A::h() { return (v1d){2.5}; }
static void pr(v4l v) { long *p = (long *)&v; printf("%ld %ld %ld %ld %d\n", p[0], p[1], p[2], p[3], at(p, 32)); }
template <class T> T id(T t) { return t; }
static v4l rec(int n, v4l v) { if (!n) return v; ((long *)&v)[n & 3] += n; return rec(n - 1, v); }
int main() {
  C c; c.k = 5; c.z = 6; B *b = &c; A *a = &c; pr(b->f(7)); pr(a->f(8)); pr(a->A::f(9)); v2l g = a->g(4); printf("%ld %ld\n", ((long *)&g)[0], ((long *)&g)[1]);
  v1d h = a->h(); printf("%g\n", *(double *)&h); pr(rec(9, (v4l){1, 2, 3, 4})); auto fp = &id<v4l>; pr(fp(id((v4l){4, 3, 2, 1})));
  v4l (A::*m)(int) = &A::f; pr((a->*m)(1)); auto l = [](v4l v) { return v; }; pr(l((v4l){9, 8, 7, 6})); v4l (*lp)(v4l) = l; pr(lp((v4l){1, 1, 2, 2}));
  v4l t = c.k > 1 ? b->f(1) : a->f(2); pr(t);
}
