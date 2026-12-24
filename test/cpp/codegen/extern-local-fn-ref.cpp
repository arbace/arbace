extern "C" int printf(const char *, ...);
// a block-scope extern reference to function, the namespace's: g++ 15.2 prints 5
int g(int x) { return x + 1; }
int f() { extern int (&fr)(int); return fr(4); }
int (&fr)(int) = g;
int main() { printf("%d\n", f()); }
