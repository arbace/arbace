namespace M { struct A { int f(int, int = 1); }; int A::f(int a = 8, int b) { return a + b; } } int main() { return M::A().f(1, 2); }
