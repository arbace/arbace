// cpp-lookup-late-1225: names and argument-dependent lookup see what is declared before the place that asks; refused before
int h(long); template <class T> auto f(T t) -> decltype(h(t)); template <class T> constexpr int v = sizeof(h(T())); int h(double); int a = sizeof(f(1)); int b = v<int>;
