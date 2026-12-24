constexpr int f(int x) { return x > 2 ? throw 1 : x; } int main() { static_assert(f(5) == 5); }
// error: '<throw-expression>' is not a constant expression
