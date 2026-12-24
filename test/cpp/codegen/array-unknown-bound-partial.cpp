// a partial specialization X<T[N]> does not match an array of unknown bound, T[] ([temp.deduct.type]/8): it had matched
// with N nil, a NullPointerException (barrier.use)
#include <cstdio>
template <class T> struct E { static constexpr int v = 0; };
template <class T, unsigned long N> struct E<T[N]> { static constexpr int v = 100 + (int)N; };
template <class T> struct E<T[]> { static constexpr int v = 1; };
template <class T> struct F { static constexpr int v = 0; };
template <class T, unsigned long N> struct F<T[N]> { static constexpr int v = 100 + (int)N; };
int main() { std::printf("%d %d %d %d\n", E<int[]>::v, E<int[3]>::v, F<int[]>::v, F<int[4]>::v); }
