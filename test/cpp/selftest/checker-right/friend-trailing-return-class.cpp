class Q { int v = 4; template <class U> friend auto g(const U &o) -> decltype(o.v); }; template <class U> auto g(const U &o) -> decltype(o.v) { return o.v; } int main() { return g(Q()); }
