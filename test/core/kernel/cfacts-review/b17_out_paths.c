static int f(int *p, int c) { switch (c) { case 1: return 0; } *p = 3; return 1; }
static int g(int *p, int c) { ({ if (c) return 0; 1; }); *p = 3; return 1; }
static int h(int *p, int c) { do { if (c) break; return 5; } while (0); *p = 3; return 1; }
static int k(int *p, int c) { c && ({ return 0; 1; }); *p = 3; return 1; }
static int l(int *p, int c) { while (c) ; *p = *p + 1; return 1; }
static int m(int *p, int c) { *p = c ? *p : 1; return 1; }
int main(void) { int x = 7; f(&x, 1); g(&x, 1); h(&x, 0); k(&x, 1); int r = x == 7; l(&x, 0); m(&x, 1); return !(r && x == 8); }
