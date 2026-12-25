// cpp-adl-off-1225: new of an array of arrays without an initializer constructs every element, in a constant and at run time ([expr.new]/22): each row's first alone was. g++ 15.2 refuses some()'s constant (a bug of its own): clang++ 23's output
extern "C" int printf(const char *, ...);
int next; struct E { int i; E() : i(++next) {} ~E() {} };
struct Q { int i; constexpr Q() : i(4) {} constexpr Q(int i) : i(i) {} constexpr ~Q() {} }; struct M { int a = 3, b = 5; }; struct W { Q q[2]; M m; };
template <class T, class F> constexpr long sum(T *p, int n, F f) { long r = 0; for (int i = 0; i < n; i++) for (auto &x : p[i]) r = r * 10 + f(x); return r; }
constexpr long plain() { auto p = new Q[2][3]; long r = sum(p, 2, [](Q &q) { return q.i; }); delete[] p; return r; }
constexpr long three() { auto p = new Q[2][2][2]; long r = sum(p[0], 2, [](Q &q) { return q.i; }) * 10000 + sum(p[1], 2, [](Q &q) { return q.i; }); delete[] p; return r; }
constexpr long members() { auto p = new M[2][2]; long r = sum(p, 2, [](M &m) { return m.a + m.b; }); delete[] p; return r; }
constexpr long nested() { auto p = new W[2][2]; long r = sum(p, 2, [](W &w) { return w.q[1].i + w.m.b; }); delete[] p; return r; }
constexpr long some() { auto p = new Q[2][3]{{1, 2}, {3}}; long r = sum(p, 2, [](Q &q) { return q.i; }); delete[] p; return r; }
constexpr long value() { auto p = new M[2][2](); auto q = new int[2][2](); long r = sum(p, 2, [](M &m) { return m.a; }) * 10 + q[1][1]; delete[] p; delete[] q; return r; }
template <class T> constexpr long tmpl(int n) { auto p = new T[n]; long r = sum(p, n, [](Q &q) { return q.i; }); delete[] p; return r; }
int main() {
  constexpr long a = plain(), b = three(), c = members(), d = nested(), e = some(), f = value(), g = tmpl<Q[2]>(3);
  printf("%ld %ld %ld %ld %ld %ld %ld\n", a, b, c, d, e, f, g);
  int n = 3; printf("%ld %ld %ld %ld %ld %ld %ld\n", plain(), three(), members(), nested(), some(), value(), tmpl<Q[2]>(n));
  auto p = new E[2][2]; printf("%d %d %d %d\n", p[0][0].i, p[0][1].i, p[1][0].i, p[1][1].i); delete[] p;
}
