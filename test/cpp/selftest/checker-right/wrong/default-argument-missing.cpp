namespace N { int n(int, int); } int N::n(int a = 8, int b) { return a + b; } int main() { return 0; } // error: default argument missing
