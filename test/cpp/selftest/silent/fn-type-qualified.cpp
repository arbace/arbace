// cpp-decltype-function-1224: a qualified declarator whose function type comes by decltype or a typedef redeclares the
// namespace's function, as g++ 15.2 and clang++ 23 take `decltype(nf) N::g;` (main's run, 2026-12-24); before, refused as a
// variable of that type
#include <stdio.h>
typedef int F(int);
int nf(int x) { return x; }
namespace N { int g(int); int h(int); }
decltype(nf) N::g;
F N::h;
int N::g(int x) { return x + 1; }
int N::h(int x) { return x + 2; }
int main() { printf("%d %d\n", N::g(1), N::h(1)); return 0; }
