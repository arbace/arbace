struct B { int T = 1; }; template <class T> struct A : B { int T = 2; }; int main() { return A<int>().T - 2; }
