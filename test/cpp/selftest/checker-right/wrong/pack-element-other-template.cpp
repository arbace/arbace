template <int N> struct ic { }; template <long N> struct lc { }; template <int... N> int c(ic<N>...) { return 0; } int main() { return c(ic<4>(), lc<5>()); } // error: no matching function
