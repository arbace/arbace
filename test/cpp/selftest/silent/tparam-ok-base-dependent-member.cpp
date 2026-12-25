#include <stdio.h>
template <class U> struct W { int T = 9; };
template <class T> struct A : W<T> { int f() { return this->T; } };
int main() { printf("%d\n", A<int>().f()); }
