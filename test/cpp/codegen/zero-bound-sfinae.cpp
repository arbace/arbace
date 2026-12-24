// a zero array bound while a signature is substituted is a deduction failure, [temp.deduct.general]/11 (review CT1): f<int>, h<0>, k<int>
#include <cstdio>
template <class T> char f(T, char (*)[sizeof(T) == 1 ? 1 : 0] = 0);
template <class T> long f(...);
template <int N> char h(char (*)[N]);
template <int N> long h(...);
template <class T> char k(char (*)[sizeof(T) - 4]);
template <class T> long k(...);
int main() { std::printf("%d %d %d %d %d %d\n", (int)sizeof(f<char>('a')), (int)sizeof(f<int>(1)), (int)sizeof(h<1>(0)), (int)sizeof(h<0>(0)), (int)sizeof(k<long>(0)), (int)sizeof(k<int>(0))); }
