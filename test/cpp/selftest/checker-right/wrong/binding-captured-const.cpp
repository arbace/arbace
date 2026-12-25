struct Q { int a, b; }; int main() { Q q{1, 2}; auto [x, y] = q; auto m = [=] { x = 3; }; m(); } // error: read-only
