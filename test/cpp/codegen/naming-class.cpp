// cpp-diff-2-1223: a member of an ambiguous base named through the direct base that holds it, [class.access.base]/6: the object is seen
// as the naming class first, so `m.A2::v` is the A of A2 (it had read the other one). From the review.
extern "C" int printf(const char *, ...);
struct A { static int n; static int sf(int x) { return x + 1; } enum { k = 7 }; typedef int T; int v = 1; A() {}
A(const A &o) : v(o.v + 10) {} A &operator=(const A &o) { v = o.v + 100; return *this; } ~A() { n++; } int m() { return v; }
virtual int w() { return v; } }; int A::n = 0;
struct A1 : A { using A::v; }; struct A2 : A { int z = 3; }; struct M : A1, A2 { int own() { return A1::v * 10 + A2::v; }
int via() { return A1::m() + static_cast<A2 *>(this)->m(); } int stat() { return sf(1) + k + n; } };
struct Q { static int s; int q = 5; }; int Q::s = 4; struct Q1 : Q {}; struct D : Q, Q1 {}; struct V : virtual A {};
struct W : virtual A {}; struct X : V, W { int x = 9; int f() { return v + m() + sf(2); } };
int main() {
  M m; m.A1::v = 2; m.A2::v = 3; M c(m); printf("%d %d %d\n", c.own(), c.via(), c.stat()); c = m; printf("%d\n", c.own());
  M e(static_cast<M &&>(c)); printf("%d\n", e.own());
  printf("%d %d %d\n", m.sf(4), M::sf(5), (int)M::k); M *p = &m; printf("%d %d\n", p->sf(6), p->n); M::T t = 3; printf("%d\n", t);
  printf("%d %d %d\n", static_cast<A1 &>(m).v, static_cast<A1 &>(m).m(), ((A2 *)&m)->w()); A &r = static_cast<A2 &>(m); printf("%d\n", r.v);
  D d; D d2(d); d2 = d; printf("%d %d %d\n", d.s, D::s, static_cast<Q1 &>(d2).q); X x; x.v = 6; X y(x); y = x; A *a = &y;
  printf("%d %d %d\n", y.f(), a->v, static_cast<A &>(x).v);
}
