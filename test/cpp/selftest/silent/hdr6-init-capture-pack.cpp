// cpp-headers-6-1224: init-capture packs, [expr.prim.lambda.capture]/17: `[...u = t]` by copy, of an empty pack too, of a class
// moved in (its copy deleted), in a generic lambda's expansion beside the call's own pack, and `[&...u = t]` by reference, its
// sizeof...(u). Main's l2 (the limits census) with <cstdio> left out and std::move(t) written as <utility> makes it,
// static_cast<T &&>(t) (the silent rows read no libstdc++ header); g++ 15.2's and clang++ 23's output, alike (main's run,
// 2026-12-24). Before: "a variable the lambda does not capture"
extern "C" int printf(const char *, ...);
struct Mo { int v; Mo(int x) : v(x) {} Mo(Mo &&o) : v(o.v) { o.v = -1; } Mo(const Mo &) = delete; };
int s() { return 0; } template <class T, class... U> int s(T t, U... u) { return t + s(u...); }
template <class... T> auto copy(T... t) { return [...u = t] { return s(u...); }; }
template <class... T> auto move(T... t) { return [...u = static_cast<T &&>(t)] { return (u.v + ... + 0); }; }
template <class... T> auto more(int k, T... t) { return [k, ...u = t * k](auto... a) { return s((u + a)...); }; }
template <class... T> auto refs(T &...t) { return [&...u = t] { ((u += 1), ...); return sizeof...(u); }; }
int main() {
  int a = 1, b = 2;
  printf("%d copy\n%d none\n%d move\n%d more\n", copy(1, 2, 3)(), copy()(), move(Mo(4), Mo(5))(), more(10, 1, 2)(3, 4));
  printf("%zu refs\n", refs(a, b)()); printf("%d %d after\n", a, b);
}
