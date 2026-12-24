// [namespace.udecl]/14: a class's member hides a base's of the same parameter types a using-declaration names, a template's
// the template's of the same head; the others stay candidates. [over.match.copy]/1.1: no explicit constructor template in
// copy-initialization. Its output is g++ 15.2's.
extern "C" int printf(const char *, ...);
struct A {
  int f(int) { return 1; }
  int f(char) { return 2; }
  template <class T> int g(T) { return 3; }
  template <class T> int g(T *) { return 4; }
  int h(int) const { return 5; }
};
struct B : A {
  using A::f;
  using A::g;
  using A::h;
  int f(int) { return 6; }
  template <class T> int g(T) { return 7; }
  int h(int) { return 8; }
};
struct C : A {
  int f(int) { return 6; }
  template <class T> int g(T) { return 7; }
  using A::f;
  using A::g;
};
struct V { template <class T> V(T) : k(1) {} template <class T> explicit V(T *) : k(2) {} int k; };
struct W { W(const void *) : k(1) {} explicit W(int *) : k(2) {} int k; };
struct D { D(double) : k(1) {} explicit D(int) : k(2) {} int k; };
int v(V x) { return x.k; }
int d(const D &x) { return x.k; }
W w(int *p) { return p; }
int main() {
  A a; B b; C c; int i = 0; const B k{};
  printf("%d%d%d%d %d%d%d%d%d%d %d%d%d%d\n", a.f(1), a.f('c'), a.g(1), a.g(&i), b.f(1), b.f('c'), b.g(1), b.g(&i), b.h(1), k.h(1),
         c.f(1), c.f('c'), c.g(1), c.g(&i));
  V p = &i; V q(&i); W r = &i; W s(&i); D t = 1; D u(1); D x[2] = {1, 2.0};
  printf("%d%d%d %d%d%d %d%d%d%d%d\n", p.k, q.k, v(&i), r.k, s.k, w(&i).k, t.k, u.k, d(1), x[0].k, x[1].k);
}
