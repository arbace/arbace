template <class T> struct B; template <class T> struct B<T *> { void m(); }; template <class U> void B<U *>::m() { int U; } int main() { } // error: shadows template parameter
