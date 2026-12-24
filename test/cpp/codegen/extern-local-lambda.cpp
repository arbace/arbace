extern "C" int printf(const char *, ...);
// a lambda's block-scope extern declaration, the namespace's variable: g++ 15.2 prints 3
int z = 3;
int main() { auto l = [] { extern int z; return z; }; printf("%d\n", l()); }
