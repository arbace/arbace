static int f(int *p) { int v[*p]; return sizeof v; }
static int g(int *p) { typedef int T[(*p)++]; return sizeof(T); }
static int h(int *p) { int (*q)[(*p)++] = 0; return q == 0; }
static int k(int *p) { __asm__("addl $1, %0" : "+m"(*p)); return 1; }
static int l(int *p, int (*q)[*p]) { return sizeof *q; }
int main(void) { int x = 2, a[4]; int r = f(&x) == 8 && g(&x) == 8 && h(&x) && k(&x) && x == 5; x = 2; return !(r && l(&x, (void *)a) == 8); }
