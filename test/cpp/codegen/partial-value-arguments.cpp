// cpp-owed-2-1225: a decltype's operand as a non-type argument of a partial specialization, asked by each use
extern "C" int printf(const char *, ...);
template <class...> using vt = void; template <class T> T &&dv(); template <bool B, class T = void> struct ei {}; template <class T> struct ei<true, T> { using type = T; };
template <class T> constexpr int fs(int) { return sizeof(T); } template <class T, class U> constexpr U gs(T t, U u) { return t + u; } struct C { int p; template <class U> static constexpr U st(U u) { return u; } template <class U> U nm(U); }; template <int N> struct I { static const int v = N; };
template <class T, class = void> struct A1 { static const int v = 0; }; template <class T> struct A1<T, typename ei<sizeof(fs<T>(0)) == 4>::type> { static const int v = 1; };
template <class T, class = void> struct A2 { static const int v = 0; }; template <class T> struct A2<T, vt<char[sizeof(gs<T, long>(1, 2)) - 7]>> { static const int v = 1; };
template <class T, class = void> struct A3 { static const int v = 0; }; template <class T> struct A3<T, vt<I<sizeof(dv<T>().p)>>> { static const int v = 1; };
template <class T, class = void> struct A4 { static const int v = 0; }; template <class T> struct A4<T, vt<I<sizeof(T::template st<char>('c'))>>> { static const int v = 1; };
template <class T, int N> struct A5 { static const int v = 0; }; template <class T> struct A5<T, sizeof(fs<int>(0))> { static const int v = 1; };
template <class T, class = I<4>> struct A6 { static const int v = 0; }; template <class T> struct A6<T, I<sizeof(fs<T>(0))>> { static const int v = 1; };
int main() { printf("%d%d %d%d %d%d %d%d %d%d %d\n", A1<C>::v, A1<char>::v, A2<int>::v, A2<C>::v, A3<C>::v, A3<int>::v, A4<C>::v, A4<int>::v, A5<int, 4>::v, A5<int, 8>::v, A6<int>::v); }
