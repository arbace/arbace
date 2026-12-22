static int f(const int *p, int c) { return c ? p[18446744073709551615u] : p[0]; }
int main(void) { int a[3] = {1,2,3}; return f(a, 0) != 1; }
