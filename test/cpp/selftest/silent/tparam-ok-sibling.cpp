#include <stdio.h>
template <class T> int f(T t) { return (int)sizeof(T) + (int)t; }
template <class T> int g(T t) { return (int)sizeof(T) * (int)t; }
template <class U> struct S { template <class T> int h(T t) { return (int)sizeof(T) + (int)t; } template <class T> int k(T t) { return (int)sizeof(T) - (int)t; } };
int main() { S<int> s; printf("%d %d %d %d\n", f(1), g(2L), s.h('a'), s.k(1)); }
