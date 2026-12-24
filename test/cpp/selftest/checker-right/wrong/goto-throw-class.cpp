struct S { int x; constexpr S(int a) : x(a > 2 ? throw 1 : a) {} }; int main() { constexpr S s(5); return s.x; }
// error: must be initialized by a constant expression
