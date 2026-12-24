namespace M { struct A { int f(int, int = 1); }; int A::f(int a, int b = 1) { return a + b; } } int main() { return 0; } // error: redefinition of default
