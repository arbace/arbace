// std: gnu++17
// With two-units-b.cpp: `g++ -std=gnu++17 two-units-a.cpp two-units-b.cpp && ./a.out` exits with 0. The functions that both files
// define stand for a header's: without their `inline` (__inline, __inline__) the two do not link (multiple definitions).
__inline int f(int a) { return a; }
__inline__ int g(int a) { return a + 1; }
extern "C" { __inline int k(int a) { return a + 2; } }
struct S { int n; __inline int m(); };
__inline int S::m() { return n; }
__attribute__((__gnu_inline__)) extern __inline int gi() { return 7; }
int other();
int main() { S s{3}; return f(1) == 1 && g(1) == 2 && k(1) == 3 && s.m() == 3 && gi() == 7 && other() == 0 ? 0 : 1; }
