static int f(const int *p) { return *p; }
static int g(const int *p) { return *(p + 1 + 1) * 10 + *(p + 2 - 1 - 1); }
static int h(const int *p, int i) { return *(p + i - 1 - 1); }
static int e(const int *p, int c) { return c ? *p : 7; }
int main(void) { int a[4] = {1,2,3,4}, m[2][2][2] = {{{1,2},{3,4}},{{5,6},{7,8}}}; return f(a + 1 + 1) != 3 || f(&a[3] - 1 - 1) != 2 || g(a + 1) != 42 || h(a + 1, 1) != 1 || e(a + 2 + 2, 0) != 7 || f(&m[1][0][1]) != 6; }
