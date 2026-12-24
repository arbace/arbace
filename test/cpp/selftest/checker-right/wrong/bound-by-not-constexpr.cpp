constexpr int N = 2; struct S { int k; constexpr S(int a) : k(a) { } int g() const { return k; } }; int main() { constexpr S s(N); enum { e = s.g() }; return e; }
// error: g
