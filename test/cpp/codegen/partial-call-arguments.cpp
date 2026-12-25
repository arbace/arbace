// cpp-owed-2-1225: function template calls in the arguments of partial specializations and of a signature
extern "C" int printf(const char *, ...);
template <class...> using vt = void; template <class T> T &&dv(); template <bool B, class T = void> struct ei {}; template <class T> struct ei<true, T> { using type = T; }; template <bool B, class T = void> using ei_t = typename ei<B, T>::type; template <int N> struct I { static const int v = N; };
template <class T> constexpr auto hf(int) -> decltype(dv<T>().p, true) { return true; } template <class T> constexpr bool hf(...) { return false; } struct C { int p; template <class U> static constexpr bool st(U u) { return u; } static constexpr int n() { return 3; } }; template <class T, int K> constexpr int kf(T t) { return t + K; } namespace ns { template <class T> constexpr int q(T t) { return t * 2; } }
template <class T, class = void> struct B1 { static const int v = 0; }; template <class T> struct B1<T, ei_t<hf<T>(0)>> { static const int v = 1; };
template <class T, class = void> struct B2 { static const int v = 0; }; template <class T> struct B2<T, ei_t<!hf<T>(0) && sizeof(T) == 1>> { static const int v = 1; };
template <class T, class = void> struct B3 { static const int v = 0; }; template <class T> struct B3<T, vt<ei_t<T::template st<int>(1)>>> { static const int v = 1; };
template <class T, class = I<7>> struct B4 { static const int v = 0; }; template <class T> struct B4<T, I<kf<T, 3>(4)>> { static const int v = 1; };
template <class T, class = I<8>> struct B5 { static const int v = 0; }; template <class T> struct B5<T, I<ns::q<T>(4)>> { static const int v = 1; };
template <class T> using al = I<kf<T, 1>(T(1))>; template <class T> struct mb : I<hf<T>(0) ? 5 : 6> {}; template <class T, bool B = hf<T>(0)> int df(T) { return B; } template <class T> ei_t<hf<T>(0), int> sf(T) { return 1; } template <class T> ei_t<!hf<T>(0), int> sf(T) { return 2; }
int main() { printf("%d%d %d%d %d%d %d%d %d%d %d %d%d %d%d %d%d\n", B1<C>::v, B1<int>::v, B2<char>::v, B2<C>::v, B3<C>::v, B3<int>::v, B4<int>::v, B4<C>::v, B5<int>::v, B5<C>::v, al<int>::v, mb<C>::v, mb<int>::v, df(C()), df(1), sf(C()), sf(1)); }
