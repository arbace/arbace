namespace N { struct A { int f(int, int = 1); }; } int N::A::f(int a = 8, int b) { return a + b; } int main() { return N::A().f(1, 2); }
