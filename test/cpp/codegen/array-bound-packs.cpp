// cpp-owed-2-1225: a pack of array bounds deduced: each typed by its parameter
extern "C" int printf(const char *, ...);
template <int... N> int s5(int (&...a)[N]) { return (0 + ... + (a[0] * N)); } template <class T, T... N> int s6(const T (&...a)[N]) { return sizeof...(N) * 100 + (0 + ... + (a[N - 1] * N)); } template <auto... N> int s7(int (&...a)[N]) { return (0 + ... + sizeof(N)); }
template <class...> struct id { static const int v = 0; }; template <class T, int... N> struct id<T[N]...> { static const int v = (0 + ... + (N * 10)); static int s() { int r = 0; ((r = r * 10 + N), ...); return r; } };
template <int N, int... M> int s8(int (&a)[N], int (&...b)[M]) { if constexpr (sizeof...(M) > 0) return N * 10 + s8(b...); else return N; }
int main() { int a[2] = {5, 7}, b[3] = {6, 8, 9}; printf("%d %d %d %d %d %d\n", s5(a, b), s6<int>(a, b), s7(a, b), id<char[4], char[5]>::v, id<char[4], char[5]>::s(), s8(a, b, a)); }
