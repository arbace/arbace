static int x = 1;
static int f(int *p, int **pp) { *p = 5; **pp = 6; return *p; }
static int g(int **pp, const int *p) { int s = *p; **pp = 9; return s * 10 + *p; }
static int h(int **pp) { return g(pp, *pp); }
static void set(int **pp) { *pp = &x; }
int main(void) { int y = 1, *q = &y, *r = 0; int a = f(&y, &q); y = 1; int b = h(&q); y = 1; int c = g(&q, &y); set(&r); int d = f(&x, &r); return a != 6 || b != 19 || c != 19 || d != 6; }
