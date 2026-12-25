// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
struct D {}; template <class V, int I> constexpr auto z(int) -> decltype(h(*(V *)0), 1) { return 1; } template <class V, int I> constexpr char z(...) { return 2; }
static_assert(sizeof(z<D, 1>(0)) == 1); void h(D &); static_assert(sizeof(z<D, 2>(0)) == 4);
