template <class T> struct B { struct I; }; template <class U> struct B<U>::I { struct U { }; void f(int U); }; int main() { } // error: shadows template parameter
