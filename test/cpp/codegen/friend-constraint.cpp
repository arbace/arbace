// cpp-shared-ptr-1223: the constraint of a function template declared a friend in a class template, before or after its declarator. The
// clause before it had been dropped without a word: h(a, a) called the excluded friend, and <tuple>'s u < t was ambiguous.
extern "C" int printf(const char *, ...);
template <class... T> struct tup; template <class T> inline constexpr bool istup = false; template <class... T> inline constexpr bool istup<tup<T...>> = true;
template <class T> inline constexpr bool like = false; template <class... T> inline constexpr bool like<tup<T...>> = true; struct arr { int v; }; template <> inline constexpr bool like<arr> = true;
template <class T> concept Like = like<T>;
template <class... T> struct tup { int v;
  template <Like U> requires(!istup<U>) friend constexpr int f(const tup &, const U &) { return 1; }
  template <Like U> friend constexpr int g(const tup &, const U &) requires(!istup<U>) { return 1; }
  template <class U> requires(!istup<U>) friend constexpr int h(const tup &, const U &) { return 1; }
  template <Like U> requires(!istup<U>) friend constexpr int operator%(const tup &, const U &) { return 1; }
  template <Like U> requires(!istup<U>) constexpr int m(const U &) { return 1; } constexpr int m(...) { return 2; }
};
template <class... T, class... U> constexpr int f(const tup<T...> &, const tup<U...> &) { return 2; }
template <class... T, class... U> constexpr int g(const tup<T...> &, const tup<U...> &) { return 2; }
template <class... T, class... U> constexpr int operator%(const tup<T...> &, const tup<U...> &) { return 2; }
int h(...) { return 2; }
int main() { tup<int, char> a{1}; tup<long> b{2}; arr c{3};
  printf("%d%d%d %d%d%d %d%d%d %d%d%d %d%d%d\n", f(a, a), f(a, b), f(a, c), g(a, a), g(a, b), g(a, c), h(a, a), h(a, b), h(a, c), a % a, a % b, a % c, a.m(a), a.m(b), a.m(c)); }
