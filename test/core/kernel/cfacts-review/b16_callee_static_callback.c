#include <stdlib.h>
static int g = 1;
static int cmp(const void *a, const void *b) { g++; return 0; }
static int f(const int *p) { int s = *p, a[2] = {1, 2}; qsort(a, 2, sizeof *a, cmp); return *p > s; }
int main(void) { return !f(&g); }
