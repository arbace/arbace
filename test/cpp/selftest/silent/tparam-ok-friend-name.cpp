#include <stdio.h>
template <class T> struct A { friend void T(); int v = 2; };
int main() { A<int> a; printf("%d\n", a.v); }
