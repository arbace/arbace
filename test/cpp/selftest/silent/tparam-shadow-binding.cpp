template <class T> int g() { int a[2] = {1, 2}; auto [T, k] = a; return T + k; } int main() { return g<int>() - 3; }
