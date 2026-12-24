template <class T> struct A { struct I; }; template <class T> int A<T>::I::h() { return 0; } int main() { } // error: incomplete type
