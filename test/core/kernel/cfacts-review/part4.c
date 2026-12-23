extern int ext(void); extern int ext2(int *);
static int g = 1, k = 1, m = 1, v = 1;
static int f1(const int *p) { int s = *p; int w[ext()]; return s * 10 + *p; }
static int f2(const int *p) { int s = *p; (void)sizeof(int[ext()]); return s * 10 + *p; }
static int f3(int *p) { *p = 1; typedef int T[ext()]; return *p; }
static int f4(const int *p) { int s = *p; int (*q)[ext()] = 0; return s * 10 + *p; }
static void set(int *p) { *p = 2; int w[ext()]; }
int change(void) { return g = 9, k = 9, m = 9, v = 9; }
int main(void) { int r = f1(&g) == 19; g = k = m = v = 1; r = r && f2(&k) == 19; r = r && f3(&m) == 9; g = k = m = v = 1; r = r && f4(&v) == 19; set(&g); return !(r && g == 9); }
