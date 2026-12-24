void f(auto x) { int T; } template <class T> void g(auto T) { } int main() { } // error: shadows template parameter
