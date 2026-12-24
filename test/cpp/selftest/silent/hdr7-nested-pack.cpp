// cpp-headers-7-1224: an init-capture pack named in a nested lambda, its elements entities of the enclosing call operator's
// body ([expr.prim.lambda.capture]/6, /17): captured by the nested lambda's default, & and =, explicitly, [u...] and
// [&u...], two lambdas down, by a mutable enclosing lambda, of a by-reference init-capture pack, by a generic nested
// lambda, in a lambda inside the pack's expansion, of a class moved in, in the nested lambda's own init-capture pack,
// in a generic enclosing lambda, and in sizeof... and sizeof alone, no capture. Before, "an init-capture pack named in a
// nested lambda". clang++ 23's output (main's run, 2026-12-24); g++ 15.2 refuses inside's `s([&] { return u + 1; }()...)`,
// "parameter packs not expanded with '...'", its own gap: a lambda in an expansion's pattern names the pack it expands
// ([temp.variadic]/5).
extern "C" int printf(const char *, ...);
struct Mo { int v; Mo(int x) : v(x) {} Mo(Mo &&o) : v(o.v) { o.v = -1; } Mo(const Mo &) = delete; };
int s() { return 0; } template <class T, class... U> int s(T t, U... u) { return t * 10 + s(u...); }
template <class... T> auto ref(T... t) { return [...u = t] { return [&] { return (u + ...); }(); }; }
template <class... T> auto copy(T... t) { return [...u = t] { return [=] { return s(u...); }(); }; }
template <class... T> auto expl(T... t) { return [...u = t] { return [u...] { return s(u...); }(); }; }
template <class... T> auto explr(T... t) { return [...u = t]() mutable { [&u...] { ((u += 1), ...); }(); return s(u...); }; }
template <class... T> auto two(T... t) { return [...u = t] { return [&] { return [&] { return (u * ... * 1); }(); }(); }; }
template <class... T> auto mut(T... t) { return [...u = t]() mutable { [&] { ((u *= 2), ...); }(); return s(u...); }; }
template <class... T> auto byref(T &...t) { return [&...u = t] { return [&] { ((u += 5), ...); return sizeof...(u); }(); }; }
template <class... T> auto gen(T... t) { return [...u = t] { return [&](auto k) { return ((u + k) + ...); }(100); }; }
template <class... T> auto inside(T... t) { return [...u = t] { return s([&] { return u + 1; }()...); }; }
template <class... T> auto moved(T... t) { return [...u = static_cast<T &&>(t)] { return [&] { return (u.v + ... + 0); }(); }; }
template <class... T> auto size(T... t) { return [...u = t] { return [] { return (int)sizeof...(u); }(); }; }
template <class... T> auto usize(T... t) { return [...u = t] { return [] { return (int)(sizeof(u) + ...); }(); }; }
template <class... T> auto init(T... t) { return [...u = t] { return [...w = u + 1] { return s(w...); }(); }; }
template <class... T> auto gouter(T... t) { return [...u = t](auto z) { return [&] { return (u + ... + z); }(); }; }
int main() {
  int a = 1, b = 2;
  printf("%d ref\n%d copy\n%d explicit\n%d explicit ref\n", ref(1, 2, 3)(), copy(1, 2, 3)(), expl(4, 5)(), explr(1, 2)());
  printf("%d two down\n%d mutable\n", two(2, 3, 4)(), mut(1, 2, 3)());
  unsigned long n = byref(a, b)();
  printf("%lu %d %d by-reference pack\n", n, a, b);
  printf("%d generic\n%d inside\n%d moved\n%d sizeof\n", gen(1, 2)(), inside(1, 2, 3)(), moved(Mo(4), Mo(5))(), size(1, 2, 3)());
  printf("%d sizeof of each\n%d its own init-capture\n", usize((char)1, 2, 3L)(), init(1, 2)());
  printf("%d generic enclosing\n", gouter(1, 2)(10));
}
