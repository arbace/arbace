// cpp-diff-1223: a template template argument's kinds and packs, an array's bound typed by its parameter
#include <cstdio>
namespace tt1 {
extern "C" int printf(const char *, ...);
template <class T, int N = 2, class U = T> struct A {}; template <class T, class U = int> struct B {}; template <int N> struct C {}; template <class... T> struct D {}; template <class T> struct E1 {}; template <class T, int N> struct F {};
template <class T> struct id { static constexpr int v = 1; }; template <template <class...> class U, class... X> struct id<U<X...>> { static constexpr int v = 100 + sizeof...(X); }; template <template <int> class U, int N> struct id<U<N>> { static constexpr int v = 200 + N; }; template <template <class, int> class U, class T, int N> struct id<U<T, N>> { static constexpr int v = 300 + N; };
int run() { printf("%d %d %d %d %d %d %d\n", id<A<int>>::v, id<B<int>>::v, id<C<5>>::v, id<D<>>::v, id<D<int, int>>::v, id<E1<int>>::v, id<F<int, 7>>::v); return 0; }
}
namespace tt2 {
extern "C" int printf(const char *, ...);
template <template <class...> class U, class T> struct W {}; template <class T> struct id { static constexpr int v = 1; }; template <template <class...> class U, class... X> struct id<U<X...>> { static constexpr int v = 100 + sizeof...(X); }; template <class... T> struct D {}; template <class T, class U = int> struct B {};
int run() { printf("%d %d\n", id<D<>>::v, id<B<int>>::v); return 0; }
}
namespace bd3 {
extern "C" int printf(const char *, ...);
template <class T> struct id { static constexpr int v = 1; }; template <class T, int N> struct id<T[N]> { static constexpr int v = N * 100 + id<T>::v; };
template <class T> struct sz { static constexpr auto v = 0; }; template <class T, unsigned char N> struct sz<T[N]> { static constexpr auto v = N; static int f() { return sizeof(N) * 10 + (N - 6 < 0); } };
int run() { printf("%d %d %d %d %d %d\n", id<int[5]>::v, id<int[3][4]>::v, (int)sizeof(sz<char[5]>::v), sz<char[5]>::f(), 1, 2); return 0; }
}
namespace fd1 {
extern "C" int printf(const char *, ...);
template <class T> struct id { static constexpr int v = 1; };
template <class R, class... A> struct id<R(A...)> { static constexpr int v = (id<R>::v + ... + id<A>::v) + 1000 * sizeof...(A); };
template <class T> struct id<T *> { static constexpr int v = 10 + id<T>::v; };
int run() { printf("%d %d %d\n", id<int()>::v, id<int(long, char)>::v, id<int (*)(int *)>::v); return 0; }
}
int main() {
  try { printf("tt1\n"); tt1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("tt2\n"); tt2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bd3\n"); bd3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("fd1\n"); fd1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
