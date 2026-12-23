static int g = 1; static volatile int flag;
static int f(int *p) { *p = 1; flag = 1; return 0; }
static int h(const int *p) { int s = *p; while (!flag) ; return s * 10 + *p; }
static int r(int *p, volatile int *reg) { *p = 1; *reg = 2; return *reg; }
int main(void) { f(&g); int x; return h(&g) != 11 || r(&x, &flag) != 2; }
