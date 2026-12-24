// cpp-dead-case-1224 (main's u14; g++ 15.2 and clang++ 23 refuse it): the taken case a block whose last item is an if without
// an else holding the break, so execution may fall into the default: its call of a function with GNU's error attribute is
// reached and refused by name. A control, refused at c7237d8fff too: an if ends the case only when both its branches end.
extern "C" int printf(const char *, ...); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3; [[noreturn]] void out(); void out() { throw 1; }
int main() { int x = nn; switch (1) { case 1: { x = 4; if (nn == 4) break; } default: er(2); } printf("%d\n", x); }
