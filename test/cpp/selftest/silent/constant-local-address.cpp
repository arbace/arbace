// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...);
int main() { int x = 1; constexpr int *p = &x; return *p; }
