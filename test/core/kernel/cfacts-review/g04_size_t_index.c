#include <stddef.h>
static int f(const int *p, size_t i) { return p[i]; }
static int h(const int *p, unsigned long k) { return p[k - 1]; }
static int k(const int *p, int i) { return p[(size_t)i]; }
int main(void) { int a[3] = {1,2,3}; return f(a + 1, -1) != 1 || h(a + 1, 0) != 1 || k(a + 1, -1) != 1; }
