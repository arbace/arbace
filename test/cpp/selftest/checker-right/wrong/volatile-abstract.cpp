struct B { virtual int f() volatile = 0; }; struct D : B { int f() { return 2; } }; int main() { D d; } // error: abstract type
