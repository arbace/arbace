extern "C" int printf(const char *, ...);
// a block-scope extern reference bound by a local reference, written through it (main's r1.C:98): g++ 15.2 prints 4
int zz0 = 3; int &zz = zz0;
int f() { extern int &zz; int &r = zz; r = 4; return zz0; }
int main() { printf("%d\n", f()); }
