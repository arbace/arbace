template <class T> int g(T (*)[3]) { return 1; } template <class T> int g(T (*)[3], int = 0) { return 2; } int a[3]; int main() { return g(&a); } // error: ambiguous
