template <class T> void f() { int a[2] = {}; for (int T : a) { } } int main() { } // error: shadows template parameter
