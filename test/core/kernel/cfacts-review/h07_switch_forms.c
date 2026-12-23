static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) switch (i) { case 0 ... 1: s = s * 10 + p[i]; default: ; } return s; }
static int g(const int *p, int c) { int s = 0, i = 3; switch (c) case 1: while (i < 2) { case 2: s = p[i]; i = 5; } return s; }
static void h(int *p, int c) { switch (c) { int z; case 0: z = 1; *p = z; break; default: *p = 3; } }
static void k(int *p, int c) { switch (c) default: *p = 4; }
int main(void) { int a[4] = {1,2,3,4}, x = 0, y; h(&x, 1); k(&y, 0); return f(a, 3) != 12 || g(a, 2) != 4 || x != 3 || y != 4; }
