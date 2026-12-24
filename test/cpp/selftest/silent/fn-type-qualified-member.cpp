// cpp-decltype-function-1224: a class member's qualified declaration by its function type is no definition, which an
// out-of-line member declaration must be: refused, as g++ 15.2 and clang++ 23 refuse it ("must be a definition", main's run,
// 2026-12-24)
#include <stdio.h>
int nf(int x) { return x; }
struct S { int g(int); };
decltype(nf) S::g;
int S::g(int x) { return x + 1; }
int main() { printf("%d\n", S().g(1)); return 0; }
