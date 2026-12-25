struct B { int v = 4; }; template <class B> struct A : ::B { int g() { B b; return b.v; } }; int main() { return A<double>().g() - 4; }
