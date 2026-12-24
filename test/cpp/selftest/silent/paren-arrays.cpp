// cpp-small-1224: parenthesized arrays; a deleted virtual function in a vtable; a defaulted constructor defined as deleted, unused; a class
// that inherits constructors is no aggregate
#include <cstdio>
struct A { int x, y; }; struct AB { A a; int z; };
struct K { int n; K(int i) : n(i) { printf("K%d ", i); } ~K() { printf("~K%d ", n); } };
struct M { int a[3]; K k[2]; M() : a(4, 5), k(6, 7) {} };
struct V { virtual void f() = delete; virtual int g() { return 4; } };
struct N { N(int) {} }; template <class T> struct H { T t; int k; H() = default; H(int) : t(1), k(2) {} };
struct B { B(int i) : q(i) {} int q; }; struct I : B { using B::B; int z = 5; };
int g[2](1, 2);
int main() {
  int a[3](1, 2); K k[2](8, 9); AB t(A(1, 2), 3); A r(5); char c[4]("abc"); M m; V v; V *p = &v; H<N> h(1); I i{1}, j = {2}, l(3);
  printf("%d%d%d %d%d %d%d%d %d%d %s %d%d%d %d %d %d%d%d%d\n", a[0], a[1], a[2], g[0], g[1], t.a.x, t.a.y, t.z, r.x, r.y, c, m.a[0], m.a[1], m.a[2], p->g(), h.k, i.q, j.q, l.q, l.z);
}
