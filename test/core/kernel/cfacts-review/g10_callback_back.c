#include <stdlib.h>
static int g = 1, depth;
static int f(int *p);
static int cmp(const void *a, const void *b) { if (!depth++) f(&g); return 0; }
static int f(int *p) { int a[2] = {1, 2}; *p += 1; int s = *p; if (depth < 2) { depth++; if (depth == 1) { depth = 0; qsort(a, 2, sizeof *a, cmp); } } return *p * 10 + s; }
static int once;
static int deep(const int *p) { int s = *p; int b[2] = {1, 2}; extern int cb(const void *, const void *); qsort(b, 2, 4, cb); return *p * 10 + s; }
int cb(const void *a, const void *b) { once = 4; return 0; }
static int hold(const int *p) { return deep(p); }
int main(void) { int r = f(&g); once = 1; return r != 32 || hold(&once) != 41; }
