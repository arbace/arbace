struct A { typedef int T; struct B { int f(T, T = 1); }; }; int A::B::f(T a = 8, T b) { return a + b; } int main() { return A::B().f(1, 2); }
