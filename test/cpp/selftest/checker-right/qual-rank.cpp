int g(const int *const *) { return 1; } int g(const void *) { return 0; } int f(int *const *p) { return g(p) - 1; } int main() { return 0; }
