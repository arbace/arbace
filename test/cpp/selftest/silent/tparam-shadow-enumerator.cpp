template <int N> int g() { enum { N = 3 }; return N; } int main() { return g<1>() - 3; }
