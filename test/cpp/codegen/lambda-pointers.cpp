// cpp-diff-2-1223: a lambda without a capture converted to a pointer to function, [expr.prim.lambda.closure]/9: calling the pointer is as
// calling the closure, so a parameter by value of a class is copied once, by the caller; and one of a class that has no copy.
extern "C" int printf(const char *, ...);
struct C { int n; C() : n(0) {} C(const C &o) : n(o.n + 1) {} ~C() { printf("~%d ", n); } };
struct N { int v; N(int x) : v(x) {} N(const N &) = delete; };
struct M { int v; M(int x) : v(x) {} M(M &&o) : v(o.v + 10) {} };
int apply(int (*f)(C), const C &c) { return f(c); }
int main() {
  C c; int (*f)(C) = [](C x) { return x.n; }; printf("%d\n", f(c)); printf("%d\n", f(C()));
  printf("%d\n", apply([](C x) { return x.n + 5; }, c));
  int (*g)(N) = [](N x) { return x.v; }; printf("%d\n", g(N(3))); auto l = [](N x) { return x.v + 1; }; printf("%d\n", l(N(4)));
  int (*h)(M) = [](M x) { return x.v; }; printf("%d\n", h(M(5))); M m(6); printf("%d\n", h(static_cast<M &&>(m)));
  int (*k)(C, int) = [](auto x, auto i) { return x.n * 10 + i; }; printf("%d\n", k(c, 7)); C (*r)(C) = [](C x) { return x; };
  printf("%d\n", r(c).n);
}
