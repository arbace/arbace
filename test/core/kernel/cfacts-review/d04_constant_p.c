static int f(const int *p, int c) { int k = __builtin_constant_p(*p); if (c) return *p; return k; }
int main(void) { int a[2] = {1,2}; return f(a + 2, 0); }
