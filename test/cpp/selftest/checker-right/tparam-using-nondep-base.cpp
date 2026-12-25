struct B { int T = 1; }; template <class T> struct A : B { using B::T; }; int main() { return A<int>().T - 1; }
