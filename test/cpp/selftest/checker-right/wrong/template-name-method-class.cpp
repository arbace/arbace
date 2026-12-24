template <class T> struct B { void f() { struct T { }; } }; int main() { } // error: shadows template parameter
