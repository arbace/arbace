template <int... N> struct il { static constexpr int n = sizeof...(N); }; template <class... T> struct M { template <int... N> static constexpr int l = il<(N + (... + sizeof(T)))...>::n; }; int f() { return M<int, char>::l<1, 2, 3>; }
int main() { }
