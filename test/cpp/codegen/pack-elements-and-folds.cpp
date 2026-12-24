// cpp-diff-3-1223: a pack's element as the last argument in an expansion's pattern, `f(box<T>...)` ([temp.deduct.type]/9), and a
// fold-expression in a template argument, `eif_t<(same<T, U> && ...), int>` ([expr.prim.fold], [temp.variadic]/12).
extern "C" int printf(const char *, ...);
namespace one {
template <bool B, class T = void> struct eif {}; template <class T> struct eif<true, T> { using type = T; };
template <bool B, class T = void> using eif_t = typename eif<B, T>::type;
template <class T, class U> constexpr bool same = __is_same(T, U);
template <class T, class... U> eif_t<(same<T, U> && ...), int> f(T, U...) { return 1; } int f(...) { return 2; }
template <class T, int N> struct ar { T v[N]; };
template <class T, class... U> ar(T, U...) -> ar<eif_t<(same<T, U> && ...), T>, 1 + sizeof...(U)>;
template <int... Is, class = eif_t<((Is > 0) && ...)>> int g(ar<int, Is>...) { return sizeof...(Is); }
template <class... T> struct all { static constexpr bool v = (same<T, int> && ...); static constexpr int n = (sizeof(T) + ... + 0);
};
void run() { ar a{1, 2, 3}; printf("%d %d %d %d\n", f(1, 2, 3), f(1, 2, 'c'), f(1), (int)sizeof(a));
printf("%d %d %d\n", all<int, int>::v, all<int, char>::v, all<int, char>::n); printf("%d\n", g(ar<int, 2>(), ar<int, 3>())); }
}
namespace two {
template <class T> struct bx { T v; }; template <class T, class U> struct pr { T a; U b; }; template <int N> struct ic {};
template <class... T> struct tl {}; template <int... N> struct il {};
template <class... T> int a(bx<T>... x) { return (sizeof(T) + ... + 0); }
template <class... T, class... U> int b(pr<T, U>...) { return 10 * sizeof...(T) + (sizeof(U) + ... + 0); }
template <int... N> int c(ic<N>...) { return (N + ... + 0); }
template <class... T, int... N> int d(tl<T...>, il<N...>) { return sizeof...(T) * 10 + (N + ... + 0); }
template <class... T, int... N> int e(tl<bx<T>...>, il<N...>, ic<N>...) { return (sizeof(T) + ... + 0) * 10 + (N + ... + 0); }
template <class T> struct s { static constexpr int v = 0; };
template <int... N> struct s<tl<ic<N>...>> { static constexpr int v = (N * ... * 1); };
template <class... T> struct s<tl<tl<T>...>> { static constexpr int v = sizeof...(T); };
void run() { printf("%d %d\n", a(bx<int>(), bx<char>()), b(pr<int, char>(), pr<char, int>()));
printf("%d %d %d\n", c(ic<4>(), ic<5>()), d(tl<int, char>(), il<3, 4>()), e(tl<bx<int>, bx<char>>(), il<3, 4>(), ic<3>(), ic<4>()));
  printf("%d %d %d\n", s<int>::v, s<tl<ic<3>, ic<5>>>::v, s<tl<tl<int>, tl<char>>>::v); }
}
int main() { one::run(); two::run(); }
