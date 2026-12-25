#include <stdio.h>
template <class T> struct A { struct B { char c[3]; }; void f(); };
template <class B> void A<B>::f() { printf("%d\n", (int)sizeof(B)); }
int main() { A<double>().f(); }
