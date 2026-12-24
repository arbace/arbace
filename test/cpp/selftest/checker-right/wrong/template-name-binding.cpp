template <class T> void f() { int a[2] = {}; auto [T, k] = a; } int main() { } // error: shadows template parameter
