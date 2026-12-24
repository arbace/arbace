template <class T> concept Big = sizeof(T) > 2; template <Big T> struct E { int f(); }; template <class T> int E<T>::f() { return 1; } int main() { } // error: different constraints
