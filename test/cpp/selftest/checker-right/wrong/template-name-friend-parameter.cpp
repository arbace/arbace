template <class T> struct B { friend void g(int T); }; int main() { } // error: shadows template parameter
