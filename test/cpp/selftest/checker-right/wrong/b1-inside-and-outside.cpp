template <class T> struct E { int f() { return 1; } }; template <class T> int E<T>::f() { return 1; } int main() { } // error: redefinition of 'f'
