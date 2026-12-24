template <class T> struct B; template <class T> struct B<T *> { int T; }; int main() { } // error: shadows template parameter
