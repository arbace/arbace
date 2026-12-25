// cpp-owed-4-1225: refused by g++ 15.2 and clang++ 23 both
struct I { int a[2]; }; struct O { mutable I i; int z; }; constexpr O o{{{1, 2}}, 3}; constexpr int k = o.i.a[1]; int main() { return k; }
// error: (mutable 'O::i' is not
