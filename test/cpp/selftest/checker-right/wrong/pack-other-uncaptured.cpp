template <class... T> int f(int k, T... x) { auto g = [x...] { return k; }; return g(); } int main() { return f(1, 2, 3); } // error: is not captured
