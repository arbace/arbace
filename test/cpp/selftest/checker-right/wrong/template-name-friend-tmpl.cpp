template <class T> struct B { template <class T> friend void g(T); }; int main() { } // error: shadows template parameter
