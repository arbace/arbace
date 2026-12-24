template <class... T> int f(T... x) { auto g = [x...] { return (x + ... + 0); }; auto h = [&x...] { return (x + ... + 0); }; return g() + h(); } int main() { return f(1, 2, 3); }
