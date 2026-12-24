// cpp-dead-case-1224 (main's u07, varied so that no exception runs: its out() exits in place of throwing): the taken case a direct
// call of a function declared [[noreturn]] ([dcl.attr.noreturn]: it does not return), so the default is reached by no execution.
// g++ 15.2 and clang++ 23 take main's u07, printing 9. Refused at c7237d8fff, where the native parser's [[noreturn]] was not seen
// (sema's noreturn-node?), nor any call as ending a case.
extern "C" int printf(const char *, ...); extern "C" void exit(int); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3;
[[noreturn]] void out(int x);
void out(int x) { printf("%d\n", x); exit(0); }
int main() { int x = nn; switch (1) { case 1: out(9); default: er(2); } printf("%d\n", x); }
