// cpp-static-assert-1224: refused by g++ 15.2 and clang++ 23; the code generator had taken it
constexpr int f(int x) { return x ? throw 1 : 2; } static_assert(f(1)); int main() { }
