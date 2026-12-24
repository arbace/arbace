// cpp-dead-case-1224 (main's u03; g++ and clang++ take it, g++ printing 4): the taken case a block within a block ending in break.
// Refused at c7237d8fff.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; switch (1) { case 1: { { x = 4; break; } } default: er(2); } printf("%d\n", x); }
