extern "C" int printf(const char *, ...);
// a block-scope extern declaration names the namespace's variable, defined after it ([basic.def]/2.3): g++ 15.2 prints 7
int f() { extern const int k; return k; }
extern const int k = 7;
int main() { printf("%d\n", f()); }
