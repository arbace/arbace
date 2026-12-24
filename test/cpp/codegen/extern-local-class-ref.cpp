extern "C" int printf(const char *, ...);
// a block-scope extern reference of a class type, the namespace's: g++ 15.2 prints 5
struct S { int v; };
int f() { extern S &s; return s.v; }
S s0{5}; S &s = s0;
int main() { printf("%d\n", f()); }
