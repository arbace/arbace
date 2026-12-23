static int g1 = 1, g2 = 1, g3 = 1, g4 = 1, g5 = 1, g6 = 1, g7 = 1, g8 = 1; int c1(void), c2(void), c3(void), c4(void), c5(void), c6(void), c7(void), c8(void); void set(int i) { switch (i) { case 0: g1 = 9; break; case 1: g2 = 9; break; case 2: g3 = 9; break; case 3: g4 = 9; break; case 4: g5 = 9; break; case 5: g6 = 9; break; case 6: g7 = 9; break; case 7: g8 = 9; } }


static int f1(const int *p) { int s = *p; (void)sizeof(int[c1()]); return s * 10 + *p; }
static int f2(const int *p) { int s = *p; typedef int T[c2()]; return s * 10 + *p; }
static int f3(const int *p) { int s = *p; int (*q)[c3()] = 0; return s * 10 + *p; }
static int f4(const int *p) { int s = *p; (void)(int (*)[c4()])0; return s * 10 + *p; }
static int f5(const int *p) { int s = *p; __typeof__(int[c5()]) *q; return s * 10 + *p; }
static int f6(const int *p) { int s = *p; (void)sizeof(int[1][c6()]); return s * 10 + *p; }
static int g(int n, int (*a)[c7()]) { return 0; }
static int f7(const int *p) { int s = *p; g(1, 0); return s * 10 + *p; }
static int f8(const int *p) { int s = *p; (void)sizeof(*(int (*)[c8()])0); return s * 10 + *p; }
int main(void) { return f1(&g1) != 19 || f2(&g2) != 19 || f3(&g3) != 19 || f4(&g4) != 19 || f5(&g5) != 19 || f6(&g6) != 19 || f7(&g7) != 19 || f8(&g8) != 19; }
