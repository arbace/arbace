template <class T> struct A { typedef int U; int f(); }; template <class U> int A<U>::f() { U u = 300; return u; } int main() { return A<char>().f() - 300; }
