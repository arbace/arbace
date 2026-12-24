// cpp-headers-6-1224: <array>'s std::to_array as libstdc++ 15.2 declares it, its two overloads, `_Tp (&)[_Nm]` and `_Tp (&&)[_Nm]`,
// of a local class (the silent rows read no libstdc++ header): a braced list deduces both (int, 3), binds the rvalue reference alone,
// [over.match.viable]/4 with [dcl.init.ref]/5, and an lvalue array the lvalue one, the rvalue reference no lvalue. g++ 15.2's and
// clang++ 23's output, alike (main's run, 2026-12-24; main's r02b, std::to_array itself, prints `1 to_array list` by both and by ours)
extern "C" int printf(const char *, ...);
typedef decltype(sizeof 0) size_t;
template<class T, size_t N> struct arr { T e[N]; int from; };
template<class T, size_t N> arr<T, N> to_array(T (&a)[N]) { arr<T, N> r{}; for (size_t i = 0; i < N; ++i) r.e[i] = a[i]; r.from = 1; return r; }
template<class T, size_t N> arr<T, N> to_array(T (&&a)[N]) { arr<T, N> r{}; for (size_t i = 0; i < N; ++i) r.e[i] = static_cast<T &&>(a[i]); r.from = 2; return r; }
int main() {
  auto t = to_array({3, 1, 2}); int l[] = {7, 8}; auto u = to_array(l); auto v = to_array({'a', 'b', 'c', 'd'});
  printf("%d %d %d %d\n", t.e[1], (int)(sizeof t.e / sizeof t.e[0]), t.from, u.from);
  printf("%d %d %d %c\n", u.e[0] + u.e[1], (int)(sizeof u.e / sizeof u.e[0]), (int)(sizeof v.e), v.e[3]);
}
