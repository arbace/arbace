constexpr int f(int x) { return x > 2 ? throw 1 : x; } int main() { constexpr int k = f(5); return k; }
// error: must be initialized by a constant expression
