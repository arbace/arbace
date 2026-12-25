struct Q { int a[2]; bool operator==(const Q &) const = default; }; constexpr Q p{{1, 2}}, q{{1, 3}}; static_assert(p == q); int main() { } // error: static assertion failed
