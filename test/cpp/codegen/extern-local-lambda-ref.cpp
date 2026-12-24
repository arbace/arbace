extern "C" int printf(const char *, ...);
// a lambda's block-scope extern reference, the namespace's: g++ 15.2 prints 3
int z0 = 3; int &z = z0;
int main() { auto l = [] { extern int &z; return z; }; printf("%d\n", l()); }
