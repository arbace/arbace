// cpp-diff-3-1223: a non-static data member named with no object in an unevaluated operand, `decltype(S::m)`, `sizeof(T::k)`,
// [expr.prim.id.general]/4.3; and a member typedef that names the next specialization without end, [temp.inst]/2.
extern "C" int printf(const char *, ...);
struct S { int m; long k; int f(); }; template <class T> int a() { return sizeof(T::k); }
template <class T> int b(decltype(T::m) x) { return x; } template <class T> auto c(T x) -> decltype(T::k) { return x.k; }
template <class T> using M = decltype(T::m);
template <int N> struct step { static constexpr int v = N; using next = step<N + 1>; using twice = step<N * 2>; };
template <class T> struct wrap { using more = wrap<T *>; T t; };
int main() {
  M<S> z = 4; printf("%d %d %d %d %d\n", (int)sizeof(S::k), a<S>(), b<S>(3), (int)sizeof(c(S())), z); decltype(S::m) y = 2;
  printf("%d\n", y);
  printf("%d %d %d\n", step<1>::next::next::v, step<3>::twice::next::twice::v, (int)sizeof(wrap<char>::more::more)); }
