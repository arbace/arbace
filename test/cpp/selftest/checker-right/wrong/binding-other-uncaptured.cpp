struct Q { int a, b; }; int main() { Q q{1, 2}; auto [x, y] = q; auto m = [x] { return y; }; return m(); } // error: is not captured
