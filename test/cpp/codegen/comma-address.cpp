// A user's operator, and operator& are called, and the built-in comma converts neither operand ([over.match.oper]/3.3, /9); + - ~ of a class take
// its conversion function. Before (fault-classes-1223): `v << 1, 2, 3` stored the 1 alone, &m was the object's address, and
// sizeof((0, n)) its scalar's, without a word.
extern "C" int printf(const char *, ...);
struct V { int d[8]; int n; V() : n(0) {} V &operator,(int x) { d[n++] = x; return *this; } V &operator<<(int x) { d[n++] = x * 10; return *this; } };
struct W { int k; }; int operator,(W a, W b) { return a.k * 10 + b.k; } int operator,(int a, W b) { return a - b.k; }
struct A { int v; int *operator&() { return &v; } const int *operator&() const { return nullptr; } }; struct B { int v; }; int operator&(B &b) { return b.v + 1; } struct C { int v; };
struct P { int v; operator int() const { return v + 100; } }; enum class E { a, b }; int operator,(E, E) { return 42; } enum F { fa = 3 }; int operator&(F f) { return f * 2; }
template <class T> int gen(T a, T b) { return (a, b); } template <class T> bool same(T &t) { return (void *)&t == (void *)__builtin_addressof(t); }
int main() {
  V v; v << 1, 2, 3; for (int i = 0; i < v.n; i++) printf("%d ", v.d[i]); printf("%d ", v.n);
  W a{4}, b{5}; int x = (a, b), y = (7, b); int z = (a, 9); (void)a, (void)b; printf("%d %d %d ", x, y, z); for (W i{1}; i.k < 3; i.k++, b) y++; printf("%d %d\n", y, gen(a, b));
  A m{6}; const A cm{7}; B n{8}; C c{9}; F f = fa; *&m = 60; printf("%d %d %d %d %d %d ", m.v, &cm == nullptr, &n, (&c)->v, &f, *&*&c.v); printf("%d %d %d\n", (E::a, E::b), same(c), same(m) || true);
  P p{7}; int q = -p + ~p; printf("%d %d %d %d %d\n", q, +p, !p, (0, p).v, (int)sizeof((0, m)));
}
