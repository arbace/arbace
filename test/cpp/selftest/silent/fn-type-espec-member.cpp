// cpp-headers-6-1224: a member function's explicit specialization declared by its function type, `template<> decltype(nf)
// S<int>::g;` ([dcl.fct]/16), then defined: g++ 15.2 and clang++ 23 take it and print 2 3 (main's run of cpp-decltype-function's
// fn-type-espec-member, 2026-12-24). Before: "no static member g", a named limit of cpp-decltype-function-1224's
#include <stdio.h>
int nf(int x) { return x; }
template<class T> struct S { int g(int); static int h(int); };
template<> decltype(nf) S<int>::g;
template<> int S<int>::g(int x) { return x + 1; }
template<class T> int S<T>::h(int x) { return x + 2; }
int main() { printf("%d %d\n", S<int>().g(1), S<long>::h(1)); return 0; }
