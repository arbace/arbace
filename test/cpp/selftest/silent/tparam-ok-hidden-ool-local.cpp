#include <stdio.h>
template <class T> struct B { void f(); typedef char U; };
template <class U> void B<U>::f() { int U = 5; printf("%d\n", U); }
int main() { B<long>().f(); }
