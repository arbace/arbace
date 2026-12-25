// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...); inline void p(long x) { printf("%ld ", x); }
struct S { constexpr S() {} ~S() {} }; constexpr S s; int main() { p(1); }
