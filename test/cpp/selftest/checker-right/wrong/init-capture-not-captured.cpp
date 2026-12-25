int f() { auto g = [x = 5] { return [] { return x; }(); }; return g(); } // error: is not captured
