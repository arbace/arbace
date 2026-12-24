namespace N { int n(int, int = 1); } int N::n(int a, int b = 1) { return a + b; } int main() { return 0; } // error: redefinition of default
