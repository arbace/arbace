// a negative array bound in a signature substituted is a deduction failure ([temp.deduct.general]/11), the template not viable:
// f<int>, g<int> and h<-1> take the other overload, 8; the others 1 (CIC3)
#include <cstdio>
template <class T> char f(T, char (*)[sizeof(T) == 1 ? 1 : -1] = 0);
template <class T> long f(...);
template <class T> char g(char (*)[sizeof(T) == 1 ? 1 : -1]);
template <class T> long g(...);
template <int N> char h(char (*)[N]);
template <int N> long h(...);
int main() { std::printf("%d %d %d %d %d %d\n", (int)sizeof(f<char>('a')), (int)sizeof(f<int>(1)), (int)sizeof(g<char>(0)), (int)sizeof(g<int>(0)), (int)sizeof(h<1>(0)), (int)sizeof(h<-1>(0))); }
