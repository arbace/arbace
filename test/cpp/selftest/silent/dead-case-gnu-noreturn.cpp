// cpp-dead-case-1224: the taken case a call of a function declared with GNU's noreturn attribute, as [[noreturn]]. Refused at
// c7237d8fff.
extern "C" int printf(const char *, ...); extern "C" void exit(int); int er(int) __attribute__((error("no"))); int er(int) { return 1; } int nn = 3;
__attribute__((noreturn)) void out(int x) { printf("%d\n", x); exit(0); }
int main() { int x = nn; switch (1) { case 1: { x = 1; out(9); } default: er(2); } printf("%d\n", x); }
