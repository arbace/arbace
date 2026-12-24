// cpp-diff-3-1223: `auto` parameters deduced ([temp.deduct.type]/13, /18, /20): packs, partial and explicit specializations, the type of
// a value deduced with it, `template <class T, T X>`, template template parameters, defaults.
extern "C" int printf(const char *, ...);
template <class T> struct tn { static constexpr int v = 50 + sizeof(T); };
template <> struct tn<int> { static constexpr int v = 1; }; template <> struct tn<char> { static constexpr int v = 2; };
template <> struct tn<short> { static constexpr int v = 3; };
template <> struct tn<unsigned long long> { static constexpr int v = 4; };
template <> struct tn<bool> { static constexpr int v = 5; }; template <> struct tn<unsigned> { static constexpr int v = 6; };
template <> struct tn<long> { static constexpr int v = 7; }; template <> struct tn<unsigned long> { static constexpr int v = 8; };
template <> struct tn<unsigned char> { static constexpr int v = 9; };
template <class T> struct tn<T *> { static constexpr int v = 100 + tn<T>::v; };
template <class T> struct tn<const T> { static constexpr int v = 200 + tn<T>::v; };
template <class T> struct tn<T &> { static constexpr int v = 400 + tn<T>::v; };
namespace one {
template <auto X> struct A { static constexpr int id = 1; }; template <int X> struct A<X> { static constexpr int id = 2; };
template <> struct A<7> { static constexpr int id = 3; }; template <> struct A<'x'> { static constexpr int id = 4; };
template <auto... Xs> struct L { static constexpr int n = sizeof...(Xs); static int sum() { return (0 + ... + (int)Xs); }
static int ty() { return (0 + ... + tn<decltype(Xs)>::v); } };
template <class T> struct hd; template <auto X, auto... Xs> struct hd<L<X, Xs...>> { static constexpr auto v = X;
using rest = L<Xs...>; };
template <auto X> int dd(A<X>) { return tn<decltype(X)>::v * 1000 + (int)X; }
template <class T, T X> int de(A<X>) { return tn<T>::v * 1000 + (int)X; }
template <int X> int df(A<X>) { return X; } int df(...) { return -1; }
template <class T, T N> int bound(int (&)[N]) { return tn<T>::v * 1000 + (int)N; }
template <class T> struct tv { static constexpr int v = 0; };
template <class T, T X> struct tv<A<X>> { static constexpr int v = tn<T>::v; };
template <auto... Xs> int fp() { int r = 0; ((r = r * 10 + tn<decltype(Xs)>::v), ...); return r; }
template <template <auto> class Q, auto X> int tt(Q<X>) { return tn<decltype(X)>::v; }
template <auto X = 9> struct Df { static constexpr int v = X; };
template <auto X, decltype(X) Y = X + 1> struct Dy { static constexpr auto v = Y; };
void run() { int a[4]; printf("%d %d %d %d %d\n", A<5>::id, A<7>::id, A<8>::id, A<'x'>::id, A<9>::id);
printf("%d %d %d\n", L<1, 'a', 3ul>::n, L<1, 'a', 3ul>::sum(), L<1, 'a', 3ul>::ty());
  printf("%d %d %d\n", tn<decltype(hd<L<'a', 2>>::v)>::v, hd<L<'a', 2>>::rest::sum(), hd<hd<L<'a', 2>>::rest>::rest::n);
  printf("%d %d %d\n", dd(A<5>()), dd(A<'c'>()), de(A<6l>())); printf("%d %d\n", df(A<5>()), df(A<5l>()));
  printf("%d %d %d\n", tv<A<3u>>::v, tv<A<true>>::v, tv<int>::v); printf("%d\n", fp<1, 'a', true, 2u>());
  printf("%d\n", tt(A<3ul>())); printf("%d %d %d\n", Df<>::v, (int)Dy<'a'>::v, tn<decltype(Dy<'a'>::v)>::v); }
}
namespace two {
template <class T, T V> struct ic { static constexpr T v = V; using type = T; }; template <auto X> using c = ic<decltype(X), X>;
template <auto X, auto... Xs> struct sum { static constexpr int v = (int)X + sum<Xs...>::v; };
template <auto X> struct sum<X> { static constexpr int v = (int)X; };
template <int... Is> struct is {}; template <auto... Xs> int va() { int r = 0; ((r = r * 7 + tn<decltype(Xs)>::v + (int)Xs), ...);
return r; }
template <int... Is> int ex(is<Is...>) { return va<Is..., (Is * 2l)...>(); } template <class T, T... Vs> struct seq {};
template <class T, T... Vs> int sq(seq<T, Vs...>) { return va<Vs...>() + sizeof(T); }
template <auto... Vs> int sr(seq<char, Vs...>) { return va<Vs...>(); }
template <auto X> constexpr int vt = 1; template <int X> constexpr int vt<X> = 2; template <> constexpr int vt<9> = 3;
template <> constexpr int vt<'q'> = 4; template <auto X> int ft() { return 1; } template <> int ft<5>() { return 2; }
template <> int ft<'c'>() { return 3; }
template <template <auto> class Q> int tq() { return Q<'a'>::v + tn<decltype(Q<'a'>::v)>::v; }
template <auto X> struct V1 { static constexpr auto v = X; };
template <template <int> class Q> int tr() { return Q<65>::v + tn<decltype(Q<65>::v)>::v * 100; }
template <int X> struct V2 { static constexpr auto v = X + 1; };
void run() { printf("%d %d %d\n", (int)c<5>::v, (int)sizeof(c<'x'>::type), tn<c<5ul>::type>::v);
printf("%d\n", sum<1, 'a', 3l, true>::v); printf("%d %d %d\n", ex(is<1, 2>()), sq(seq<short, 3, 4>()), sr(seq<char, 'a', 'b'>()));
printf("%d %d %d %d\n", vt<4>, vt<1>, vt<9>, vt<'q'>); printf("%d %d %d %d\n", ft<4>(), ft<5>(), ft<'c'>(), ft<5u>());
printf("%d %d %d\n", tq<V1>(), tr<V1>(), tr<V2>()); }
}
int main() { one::run(); two::run(); }
