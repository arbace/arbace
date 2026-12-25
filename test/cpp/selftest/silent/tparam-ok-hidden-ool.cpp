#include <stdio.h>
template <class T> struct A { typedef int U; void f(); };
template <class U> void A<U>::f() { U u = 300; printf("%d\n", (int)u); }
int main() { A<char>().f(); }
