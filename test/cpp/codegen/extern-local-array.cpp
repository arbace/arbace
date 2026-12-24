extern "C" int printf(const char *, ...);
// a block-scope extern array of unknown bound, the namespace's: g++ 15.2 prints 2
int f() { extern int a[]; return a[1]; }
int a[3] = {1, 2, 3};
int main() { printf("%d\n", f()); }
