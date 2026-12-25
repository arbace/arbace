// cpp-owed-4-1225: refused by g++ 15.2 and clang++ 23 both
struct N { mutable int m; int k; }; constexpr N n{1, 2}; constexpr int k = n.m; int main() { return k; }
// error: (mutable 'N::m' is not
