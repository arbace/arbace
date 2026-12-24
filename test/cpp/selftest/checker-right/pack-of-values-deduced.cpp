template<int N> struct ic { }; template<int... N> int c(ic<N>...) { return 0; } int main() { return c(ic<4>(), ic<5>()); }
