#include <stdio.h>
template <class T> int f(T t) { return (int)t; }
int T = 6;
template <class T> struct S { T v; };
int main() { S<int> s{T}; printf("%d %d\n", f(3), s.v); }
