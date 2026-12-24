template <class T> void f() { bool b = requires(int T) { T + 1; }; } int main() { } // error: shadows template parameter
