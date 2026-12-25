// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
struct D {}; constexpr int h(D, long) { return 1; } template <class V, int I> constexpr int z(V v) { return h(v, 1); } static_assert(z<D, 1>(D{}) == 1); constexpr int h(D, int) { return 2; } static_assert(z<D, 2>(D{}) == 2);
