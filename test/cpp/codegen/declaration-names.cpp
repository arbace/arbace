// A member template defined outside its class with other parameter names than its declaration's: the declaration's default
// arguments and its explicit-specifier are judged in the declaration's names ([dcl.fct.default]/4, [dcl.fct.spec]/3).
// Its output is g++ 15.2's.
extern "C" int printf(const char *, ...);
template <class X> constexpr bool Int = __is_same(X, int) || __is_same(X, long);
struct S {
  int v;
  template <class... Ts> explicit(!(Int<Ts> && ...)) S(int, Ts...);
  template <int N, class T> explicit(N + sizeof(T) > 8) S(T (&)[N]);
};
template <class... Q> S::S(int a, Q... q) : v((a + ... + int(q))) {}
template <int M, class E> S::S(E (&e)[M]) : v(int(e[M - 1]) + M) {}
int f(S s) { return s.v; }
template <class... A> concept C = requires(A... a) { f({1, a...}); };
struct M {
  template <class T, class U = T> int y(T, U = U(2));
  template <class T, class U> int z(T, U, int = sizeof(T) * 10 + sizeof(U)); // the names swapped below
};
template <class Q, class R> int M::y(Q, R r) { return r; }
template <class U, class T> int M::z(U, T, int n) { return n; }
template <class K> struct N { template <class T, class U = K> int y(T, U = U(3), T = T(4)); };
template <class T> template <class U, class V> int N<T>::y(U, V v, U u) { return int(v) * 10 + u; }
int main() {
  int a[2] = {1, 2}; long b[2] = {3, 4};
  printf("%d %d %d\n", C<int, long>, C<int, double>, C<double>);
  printf("%d %d\n", __is_convertible(int (&)[2], S), __is_convertible(long (&)[2], S));
  printf("%d %d %d\n", f({1, 2, 3L}), f(a), S(b).v);
  M m; N<long> n;
  printf("%d %d %d %d %d\n", m.y(1), m.y(1, 5), m.z('c', 1), n.y('c'), n.y(1, 2));
}
