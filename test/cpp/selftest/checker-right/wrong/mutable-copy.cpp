// cpp-owed-4-1225: refused by g++ 15.2 and clang++ 23 both
struct N { mutable int m; int k; }; constexpr N n{1, 2}; constexpr N b = n; int main() { return b.k; }
// error: (mutable 'N::m' is not
