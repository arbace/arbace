static int g, arr[4]; static struct { int n; int d[3]; struct { int z; } in; } s;
static void t1(void) { g = 9; }
static int m1(int *p) { *p = 1; t1(); return *p; }
static int m2(int *p) { *p = 1; arr[2] = 9; return *p; }
static int m3(int *p) { *p = 1; (*&s).in.z = 9; return *p; }
static int m4(int *p) { *p = 1; s.d[1]++; return *p; }
static int m5(int *p, int i) { *p = 1; i[arr] = 9; return *p; }
static int m6(int *p) { *p = 1; __typeof__(s) o = {9}; s = o; return *p; }
static int m7(int *p) { *p = 1; return ({ extern int ge; ge = 9; 0; }) + *p; }
int ge;
static int m8(int *p) { *p = 1; return g + *p; }
static int m9(int *p, int d) { *p = 1; if (d) m9(&arr[3], d - 1); return *p; }
static int ma(int *p) { static int own; own = 1; if (!p) return ma(&own); *p = 9; return own; }
static int mb(int p[], int n) { for (int i = 0; i < n; i++) { p[i] = i; arr[n - 1] = 7; } return p[n - 1]; }
int main(void) { return m1(&g) != 9 || m2(&arr[2]) != 9 || m3(&s.in.z) != 9 || m4(&s.d[1]) != 2 || m5(arr + 1, 1) != 9 || m6(&s.n) != 9 || m7(&ge) != 9 || m8(&g) != 2 || m9(&arr[3], 1) != 1 || ma(0) != 9 || mb(arr, 4) != 7; }
