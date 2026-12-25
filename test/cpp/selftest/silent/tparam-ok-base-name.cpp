#include <stdio.h>
struct B { int v = 4; };
template <class B> struct A : ::B { int g() { B b; return b.v + (int)sizeof(B); } };
int main() { printf("%d\n", A<double>().g()); }
