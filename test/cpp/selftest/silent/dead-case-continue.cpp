// cpp-dead-case-1224 (main's u12; g++ and clang++ take it, g++ printing 4): the taken case a block ending in continue, of the
// enclosing for. Refused at c7237d8fff.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; for (int i = 0; i < 2; i++) switch (1) { case 1: { x += i; continue; } default: er(2); } printf("%d\n", x); }
