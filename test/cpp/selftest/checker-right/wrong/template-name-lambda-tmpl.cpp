template <class T> void f() { auto g = []<class T>(T) { }; } int main() { } // error: shadows template parameter
