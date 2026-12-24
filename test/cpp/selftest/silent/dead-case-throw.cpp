// cpp-dead-case-1224 (main's u06, whose throw is caught, varied so that no exception runs: the exceptions' runtime of this check
// aborts on a throw): the taken case an if whose else is a throw expression statement, which ends every execution entering it
// ([expr.throw]), its other branch a break, so no execution reaches the default. g++ 15.2 and clang++ 23 take main's u06,
// printing 9. Refused at c7237d8fff.
extern "C" int printf(const char *, ...); extern "C" void exit(int); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3;
int main() { int x = nn; switch (1) { case 1: if (nn == 3) { x = 9; break; } else throw 1; default: er(2); } printf("%d\n", x); }
