template <class T> struct B { template <class T> int g(T); }; int main() { } // error: shadows template parameter
