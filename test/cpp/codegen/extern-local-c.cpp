extern "C" int printf(const char *, ...);
// a block-scope extern declaration in a function of C language linkage names the global variable: g++ 15.2 prints 6
extern "C" { int z = 6; int cf() { extern int z; return z; } }
int main() { printf("%d\n", cf()); }
