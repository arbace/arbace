// cpp-implicit-copies-1224: a class whose members copy from a non-const object alone (X(X &)): its implicit copy is C(C &), no error unused,
// and each member's own constructor runs, once an element
struct X { int v; X() {} X(X &) {} };
struct C { X x; };
struct D { X x; int k; };
struct E { C c; };
struct F : D { };
struct G { X a[2]; };
C c1;
void f(const C &);
int use(C &r) { C d(r); return d.x.v; }
E e1; F f1; G g1;
int use2(E &e, F &f, G &g) { E a = e; F b(f); G h = g; return a.c.x.v; }
E ret(E &e) { return e; }
struct I { X x; I() {} I(I &) = default; };
I i1; int use3(I &i) { I j = i; return j.x.v; }
E e2 = e1;
C *nn(C &c) { return new C(c); }
E e3 = { c1 };
void thr(C &c) { throw c; }
template <class T> struct Tm { T t; };
Tm<X> t1; Tm<X> t2(t1);
bool q1 = __is_constructible(C, C &), q2 = __is_constructible(C, const C &), q3 = __is_constructible(C, C);
void arr2() { E a2[2] = { e1, e2 }; }
struct L { E e; L(E &x) : e(x) {} };
E co(bool b) { return b ? e1 : e2; }
E cm() { return (1, e1); }
struct Q { union { int i; float f; }; X x; };
E fin = e1;
struct U { static E e; }; E U::e = e1;
struct V { E e = e1; }; V v1; V v2 = v1;
E memp(E C::*p, C &c);
E last;
extern "C" int printf(const char *, ...);
struct Y { int v; Y(int x) : v(x) {} Y(Y &o) : v(o.v + 1) { o.v += 10; } };
struct YC { Y y; int k; }; struct YA { Y y[2]; }; struct YD : YC { };
template <class T> constexpr int cc = __is_constructible(T, const T &) * 100 + __is_constructible(T, T &) * 10 + __is_constructible(T, T);
int main() { YC a{Y(1), 5}; YC b = a; YC c(b); printf("%d %d %d\n", a.y.v, b.y.v, c.y.v); YA m{{Y(3), Y(4)}}; YA n = m; printf("%d %d %d %d\n", m.y[0].v, m.y[1].v, n.y[0].v, n.y[1].v);
 YD d{{Y(6), 1}}; YD e = d; printf("%d %d\n", d.y.v, e.y.v); printf("%d %d %d %d %d\n", cc<X>, cc<C>, cc<E>, cc<YA>, cc<YD>); }
