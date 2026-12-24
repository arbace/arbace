namespace N { inline namespace V { int n(int, int = 1); } } int N::n(int a = 8, int b) { return a + b; } int main() { return N::n(1, 2); }
