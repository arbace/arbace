// cpp-dead-case-1224 (main's u05; g++ and clang++ take it, g++ printing 3): the taken case a block ending in return. Refused at
// c7237d8fff.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; switch (1) { case 1: { printf("%d\n", x); return 0; } default: er(2); } printf("%d\n", x); }
