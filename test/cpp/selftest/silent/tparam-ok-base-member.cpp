#include <stdio.h>
struct B { int T = 7; };
template <class T> struct A : B { int f() { return T; } };
int main() { printf("%d\n", A<double>().f()); }
