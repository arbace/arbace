struct S { int b; constexpr S(int x) : b(x * 2) {} constexpr int g() const { return b; } }; template <int N> int h() { constexpr S s(N); int z[s.g()]; return sizeof z; } int r() { return h<3>(); }
int main() { }
