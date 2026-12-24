template <class T, class U> struct D { int f(); }; template <class T, class U> int D<U, T>::f() { return 1; } int main() { } // error: does not refer into a class template
