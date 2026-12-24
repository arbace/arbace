namespace N { int n(int, int = 1); } int n(int, int); int N::n(int a = 8, int b) { return a + b; } int main() { return N::n(1, 2); }
