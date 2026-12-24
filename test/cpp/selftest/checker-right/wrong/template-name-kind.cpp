template <class T> struct B { template <int T> int g(); }; int main() { } // error: shadows template parameter
