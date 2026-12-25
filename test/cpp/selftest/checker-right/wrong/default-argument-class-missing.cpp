namespace N { struct A { int f(int, int); }; } int N::A::f(int a = 8, int b) { return a + b; } int main() { return 0; } // error: default argument missing
