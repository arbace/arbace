// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
extern "C" int printf(const char *, ...);
inline constexpr int a = 5 % 0; int main() { }
