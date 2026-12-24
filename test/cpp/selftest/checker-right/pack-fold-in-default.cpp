template <bool B> struct eif; template <> struct eif<true> { using type = int; }; template <int N> struct ar { }; template <int... Is, class = typename eif<((Is > 0) && ...)>::type> int g(ar<Is>...) { return 1; } int f() { return g(ar<2>(), ar<3>()); }
int main() { }
