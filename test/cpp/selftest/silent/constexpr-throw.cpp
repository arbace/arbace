// cpp-goto-1224: a constexpr variable whose initializer throws, [expr.const]/5: it ran, and threw
constexpr int f(int x) { return x > 2 ? throw 1 : x; } int main() { constexpr int k = f(5); return k; }
