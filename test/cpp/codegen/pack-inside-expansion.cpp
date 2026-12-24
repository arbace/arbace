extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); static constexpr int z = (0 + ... + sizeof(T)); };
template <int... N> struct A {
  using nn = TL<TL<il<N>, il<N...>>...>;
  using mix = TL<TL<il<N, N...>, il<N..., N>>...>;
};
template <int... N> constexpr int fs(il<N...>) { return il<(N + il<N...>::s)...>::s; }
template <int... N> constexpr int fn(il<N...>) { return il<(N * sizeof...(N))...>::s; }
template <int... N> constexpr int ff(il<N...>) { return il<(N + (0 + ... + N))...>::s; }
template <class... T> struct B {
  using a = TL<TL<T, TL<T...>>...>;
  using b = TL<TL<T, T...>...>;
  template <class... U> using c = TL<TL<T, TL<U...>>...>;
  template <class... U> using d = TL<TL<T, U...>...>;
};
template <class... T> constexpr int g(T...) { return TL<TL<T, TL<T...>>...>::n * 10 + TL<TL<T, T...>...>::n; }
template <int... N> struct S { using fl = il<(N + il<N...>::s)...>; };
template <class T, T... V> struct Q { static constexpr int k = il<(V + (0 + ... + V))...>::s; };
template <class... T> struct M { template <int... N> struct I : il<(N + (0 + ... + sizeof(T)))...>, TL<T..., TL<T...>> {}; template <int... N> static constexpr int r = il<(N + (sizeof(T) + ...))...>::s; template <int... N> static constexpr int l = il<(N + (... + sizeof(T)))...>::s; };
int main() {
  P(Q<int, 1, 2, 3>::k); P((int)M<int, char>::I<1, 2, 3>::s); P(M<int, char>::r<1, 2, 3>); P(M<int, char>::l<1, 2, 3>);
  P(same<A<1, 2>::nn, TL<TL<il<1>, il<1, 2>>, TL<il<2>, il<1, 2>>>>);
  P(same<A<1, 2>::mix, TL<TL<il<1, 1, 2>, il<1, 2, 1>>, TL<il<2, 1, 2>, il<1, 2, 2>>>>);
  P(fs(il<4, 5, 6>())); P(fn(il<4, 5, 6>())); P(ff(il<4, 5, 6>())); P(S<4, 5, 6>::fl::s);
  P(same<B<int, char>::a, TL<TL<int, TL<int, char>>, TL<char, TL<int, char>>>>);
  P(same<B<int, char>::b, TL<TL<int, int, char>, TL<char, int, char>>>);
  P(same<B<int, char>::c<long, short, long>, TL<TL<int, TL<long, short, long>>, TL<char, TL<long, short, long>>>>);
  P(same<B<int, char>::d<long, short, long>, TL<TL<int, long, short, long>, TL<char, long, short, long>>>);
  P(g(1, 'a', 2l));
  printf("\n");
}
