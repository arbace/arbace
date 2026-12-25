template <class T> struct B { template <template <class> class T> int g(); }; int main() { } // error: shadows template parameter
