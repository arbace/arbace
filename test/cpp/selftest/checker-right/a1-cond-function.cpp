int a(int x) { return x; } int b(int x) { return x; } int main() { int c = 1; int (&r)(int) = c ? a : b; int (*p)(int) = &(c ? a : b); return r(0) + p(0); }
