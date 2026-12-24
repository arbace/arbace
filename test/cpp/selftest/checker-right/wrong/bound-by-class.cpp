struct S { int k; constexpr S(int a) : k(a) { } constexpr int g() const { return k; } }; template <class T> int f() { constexpr S s(2); int z[s]; return sizeof z; } int main() { return f<int>(); }
// error: could not convert an expression of type S to an integral type
