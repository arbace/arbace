static void z(int *p, int n) { for (int i = 0; i < n; i++) p[i] = 7; }
static void zz(int *p, int lo, int hi) { for (int i = lo; i < hi; i++) p[i] = 7; }
static void back(int *p, int n) { for (int i = n; i > 0; i--) p[-i] = 7; }
static void half(int *p, int n) { if (!n) return; z(p, n / 2); z(p + n / 2, n - n / 2); }
static void neg(int *p, unsigned char k) { p[-k] = 7; }
static void sgn(int *p, int k) { p[k & 3] = 7; p[k % 2] = 7; p[(unsigned)k >> 31] = 7; p[!k] = 7; }
static void cond(int *p, int k) { p[k < 0 ? -1 : 0] = 7; }
static void post(int *p) { int i = 1; p[i--] = 7; p[i--] = 7; p[i] = 7; }
static void lng(int *p, long i) { while (i > -2) p[i--] = 7; }
static void strct(struct { int k; } *q, int *p) { p[q->k] = 7; }
int main(void) { int a[6] = {0}; z(a, 6); zz(a + 2, -2, 1); back(a + 2, 2); half(a, 4); neg(a + 1, 1); sgn(a + 1, -1); cond(a + 1, -1); post(a + 1); lng(a + 2, 1); int s = 0; for (int i = 0; i < 6; i++) s += a[i]; return s != 42; }
