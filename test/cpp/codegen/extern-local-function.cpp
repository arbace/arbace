extern "C" int printf(const char *, ...);
// a block-scope extern function declaration, called and bound by a reference (a control, right before the cure): g++ 15.2 prints 30
int f() { extern int g(int); int (&r)(int) = g; return g(1) + r(2); }
int g(int x) { return x * 10; }
int main() { printf("%d\n", f()); }
