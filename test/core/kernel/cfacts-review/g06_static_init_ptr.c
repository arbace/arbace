static int g = 1, h = 1, k[2] = {1, 1};
static struct { int *a; long b; int *c[2]; } tab = { .c = { [1] = &h } };
static int f1(const int *p) { static int *q = &g; int s = *p; *q = 9; return s * 10 + *p; }
static int f2(const int *p) { int s = *p; *tab.c[1] = 9; return s * 10 + *p; }
static int *const ck = k + 1;
static int f3(const int *p) { int s = *p; ck[0] = 9; return s * 10 + *p; }
int main(void) { return f1(&g) != 19 || f2(&h) != 19 || f3(&k[1]) != 19; }
