// cpp-words-2-1224 (the dropped words' rstr): __restrict at the top of a parameter's type and on a member function, kept words, the
// control of words-restrict: no part of the function's type ([dcl.fct]/5 for the parameter), f(int *__restrict) and f(int *) one function
extern "C" int printf(const char *, ...);
struct S { int v; void m() __restrict; int n() const __restrict { return v; } }; void S::m() __restrict { v = 4; } int f(int *__restrict p) { return *p; } int f(int *p);
int main() { S s; s.m(); int x = 3; int *__restrict q = &x; printf("%d %d %d\n", s.n(), f(&x), *q); }
