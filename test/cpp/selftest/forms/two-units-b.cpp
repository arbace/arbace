// std: gnu++17
// The second unit of two-units-a.cpp, which says how to build them.
__inline int f(int a) { return a; }
__inline__ int g(int a) { return a + 1; }
extern "C" { __inline int k(int a) { return a + 2; } }
struct S { int n; __inline int m(); };
__inline int S::m() { return n; }
int gi() { return 7; }
int other() { S s{4}; return f(0) + g(-1) + k(-2) + s.m() - 4; }
