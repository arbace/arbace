// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...); inline void p(long x) { printf("%ld ", x); }
struct S { int k; S(int x) : k(x) {} }; constexpr S s(1); int main() { p(s.k); }
