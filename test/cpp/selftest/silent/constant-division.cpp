// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...); inline void p(long x) { printf("%ld ", x); }
constexpr int a = (-2147483647 - 1) / -1; int main() { p(a); }
