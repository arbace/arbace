template <class T> struct B { void f(int); }; template <class T> void B<T>::f(int T) { } int main() { } // error: shadows template parameter
