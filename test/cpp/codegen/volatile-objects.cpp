// A volatile object's type wherever its value, a subobject or `this` is named, and its accesses' results (doc/core/SPEC.md 12.11, 51).
extern "C" int printf(const char *, ...); extern "C" void *malloc(unsigned long); void *operator new(unsigned long, void *p) { return p; }
volatile struct { int a; int q[2]; } z = {1, {2, 3}}; const volatile struct { int a; } cz[2] = {{4}, {5}};
template <class T> constexpr int k = 0; template <class T> constexpr int k<volatile T> = 1; template <class T> constexpr int k<const volatile T> = 3;
template <class T> constexpr int k<T &> = 10 + k<T>; template <class T> constexpr int k<T *> = 100 + k<T>;
int gi;
struct S {
  int x; int y[2]; S *n; int b : 3; mutable int m; int &r; volatile int v;
  int g() volatile { return k<decltype((x))>; } int h() volatile { return k<decltype(this)>; }
  int ov() { return 1; } int ov() volatile { return 2; } int ov() const { return 3; } int ov() const volatile { return 4; }
};
struct D : S { int w; };
volatile S vs = {1, {2, 3}, nullptr, 2, 7, gi, 8}; volatile D vd = {{1, {2, 3}, nullptr, 2, 7, gi, 8}, 9};
const volatile S cvs = {1, {2, 3}, nullptr, 2, 7, gi, 8}; int S::*pm = &S::x;
template <class T> int f(T &) { return k<T>; } template <class T> int g(T &&) { return k<T>; } template <class T> int h(T) { return k<T>; }
int o(int &) { return 1; } int o(volatile int &) { return 2; } int o(const int &) { return 3; } int o(const volatile int &) { return 4; }
int op(int *) { return 1; } int op(volatile int *) { return 2; }
struct C { volatile int v; int w; C() : v(1), w(2) {} C(const C &c) : v(c.v + 1), w(c.w) {} };
struct P { volatile int v; int w; };
int main() {
  printf("%d %d %d %d\n", f(z), f(z.a), f(cz[1]), f(cz[1].a));
  printf("%d %d %d %d %d %d %d %d\n", f(vs.x), f(vs.y[1]), f(vs.n), f(vs.m), f(vs.r), f(vs.v), f(vs.*pm), f(static_cast<volatile S &>(vd).x));
  printf("%d %d %d %d %d\n", f(vd.x), f(vd.w), g(vs.x), h(vs.x), g(vs.y));
  printf("%d %d %d %d %d %d %d\n", vs.g(), vs.h(), vs.ov(), cvs.ov(), vd.ov(), const_cast<S &>(vs).ov(), const_cast<const S &>(vs).ov());
  printf("%d %d %d %d %d %d\n", o(vs.x), o(vd.y[0]), o(cvs.x), o(vs.r), op(&vs.x), op(vs.y));
  auto &r = vs.x; auto c = vs.x; auto *p = &vs.y[0]; decltype(auto) d = (vs.y[1]); auto &&u = vs.m;
  printf("%d %d %d %d %d\n", k<decltype(r)>, k<decltype(c)>, k<decltype(p)>, k<decltype(d)>, k<decltype(u)>);
  volatile int l = 5, *lp = &l; auto cc = [l, lp] { return k<decltype(l)> * 10 + l + *lp; }; auto cr = [&] { return k<decltype((l))>; };
  printf("%d %d\n", cc(), cr());
  volatile int a[3] = {1, 2, 3}; int s = 0; for (auto &x : a) { s += x; x = 0; } for (auto x : a) s += x; printf("%d %d %d\n", s, a[0], (l, 3));
  vs.b = 3; int w1 = ++vs.b; int w2 = --vs.b; int w3 = vs.b++; int w4 = (vs.b = 9); vs.b |= 2; printf("%d %d %d %d %d %d\n", w1, w2, w3, w4, vs.b, cvs.b);
  volatile struct { unsigned u : 3; bool t : 1; } ub = {7, false}; int w5 = ++ub.u; int w6 = --ub.u; bool w7 = ub.t = true; printf("%d %d %d\n", w5, w6, w7);
  using V = volatile int; V *q = new V(3); *q += 2; printf("%d %d\n", *q, k<V>); delete q;
  volatile bool b = false; b |= true; b = !b; int j = l++; j += ++l; ++(++l); (l += 2) -= 1; printf("%d %d %d\n", b, j, l);
  volatile float fl = 1.5f; fl *= 2; volatile char ch = 'a'; ch++; printf("%g %c %d\n", fl, ch, k<volatile S> + k<const volatile int[2]>);
  volatile S *vp = new (malloc(sizeof(S))) volatile S{1, {2}, nullptr, 1, 2, gi, 4}; printf("%d %d\n", vp->x + vp->y[1], f(vp->x));
  volatile int m2[2][2] = {{1, 2}, {3, 4}}; volatile int(&mr)[2] = m2[1]; mr[0] = 9; printf("%d %d\n", m2[1][0], f(m2[1][1]));
  C c1, c2(c1); P p1{3, 4}, p2 = p1, p3; p3 = p2; p3.v++; printf("%d %d %d %d\n", c2.v, c2.w, p3.v, p3.w);
}
