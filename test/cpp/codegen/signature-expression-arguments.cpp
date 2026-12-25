// cpp-owed-2-1225: expressions of a signature's arguments, mangled as written; a call nothing of which is dependent by its function
extern "C" int printf(const char *, ...);
template <bool B, class T = void> struct ei {}; template <class T> struct ei<true, T> { using type = T; }; template <bool B, class T = void> using ei_t = typename ei<B, T>::type; template <class T> T &&dv(); template <int N> struct I { static const int v = N; };
template <class T> constexpr auto hf(int) -> decltype(dv<T>().p, true) { return true; } template <class T> constexpr bool hf(...) { return false; } struct C { int p; template <class U> static constexpr bool st(U u) { return u; } }; template <class T, int K> constexpr int kf(T t) { return t + K; } namespace ns { template <class T> constexpr int q(T t) { return t * 2; } }
template <class T> ei_t<hf<T>(0), int> sf(T) { return 1; } template <class T> ei_t<!hf<T>(0), int> sf(T) { return 2; }
template <class T> int sg(T, ei_t<hf<T>(0), int>) { return 3; } template <class T> int sg(T, ...) { return 4; }
template <class T, int N> I<kf<T, N>(4)> sh(T) { return {}; } template <class T> int si(T, char (*)[sizeof(kf<T, 1>(T())) - 3] = 0) { return 5; } template <class T> int si(T, long, int = 0) { return 6; }
template <class T> I<ns::q<int>(sizeof(T))> sj(T) { return {}; } template <class T, class = ei_t<hf<T>(0)>> int sk(T) { return 7; } template <class T, int = kf<T, 2>(1)> int sl(T) { return 8; }
template <class T> struct M { template <class U> ei_t<hf<U>(0) && hf<T>(0), int> m(U); template <class U> ei_t<!hf<U>(0), int> m(U); }; template <class T> template <class U> ei_t<hf<U>(0) && hf<T>(0), int> M<T>::m(U) { return 9; } template <class T> template <class V> ei_t<!hf<V>(0), int> M<T>::m(V) { return 10; }
template <class T> ei_t<hf<T>(0), int> rd(T); template <class U> ei_t<hf<U>(0), int> rd(U) { return 11; }
int main() { printf("%d%d %d%d %d %d %d %d%d %d%d\n", sf(C()), sf(1), sg(C(), 1), sg(1, 1), sh<int, 3>(1).v, si(1), sj('a').v, sk(C()), sl(1), M<C>().m(C()), M<C>().m(1)); printf("%d\n", rd(C())); }
