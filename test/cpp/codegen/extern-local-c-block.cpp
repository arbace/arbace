extern "C" int printf(const char *, ...);
// a linkage specification cannot stand at block scope ([dcl.link]/5: only at namespace scope): g++ 15.2 and clang++ 23 refuse it
extern "C" { int cz = 4; }
int f() { extern "C" int cz; return cz; }
int main() { printf("%d\n", f()); }
