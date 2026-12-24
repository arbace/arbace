// cpp-dead-case-1224 (main's u01; g++ 15.2 and clang++ 23 take it, g++ printing 4): a constant switch whose taken case is a block
// ending in break -- switch-ends? looks through a block -- so the default's call of a function with GNU's error attribute is reached
// by no execution. Refused at c7237d8fff, whose switch-dead-items ended the live part only at an item that is itself a break.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; switch (1) { case 1: { x = 4; break; } default: er(2); } printf("%d\n", x); }
